/* CLE + MemServe: tracked heap lists on top of the C runtime. */
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include "../src/CLE/EXTERN.H"
#include "../src/MEMSERVE/EXTERN.H"

void TOPLEVEL CLE_Initialize(void) {}

void TOPLEVEL CLE_Report(char *message, sint32 value) {
    fprintf(stderr, "%s %ld\n", message, value);
}

typedef struct Block {
    struct Block *prev, *next;
    void *raw;
    uint8 temp;
} Block;

typedef struct { Block head; } List;

void TOPLEVEL MemServe_Initialize(void) {}

MEMSERVE_LISTHANDLE TOPLEVEL MemServe_CreateList(void) {
    List *l = calloc(1, sizeof *l);
    if (l) l->head.prev = l->head.next = &l->head;
    return l;
}

void *TOPLEVEL MemServe_Allocate(MEMSERVE_LISTHANDLE h, uint32 size, uint32 align, uint8 flags) {
    List *l = h;
    size_t a = align < 16 ? 16 : align;
    size_t offset = (sizeof(Block) + a - 1) / a * a;
    uint8 *raw = _aligned_malloc(offset + size + 1, a);
    Block *b;
    if (!l || !raw) return NULL;
    b = (Block *)(raw + offset) - 1;
    b->raw = raw;
    b->temp = (flags & MEMSERVE_TEMP) != 0;
    b->next = l->head.next;
    b->prev = &l->head;
    b->next->prev = b;
    l->head.next = b;
    return raw + offset;
}

static void release(Block *b) {
    b->prev->next = b->next;
    b->next->prev = b->prev;
    _aligned_free(b->raw);
}

uint8 TOPLEVEL MemServe_Free(MEMSERVE_LISTHANDLE h, void *location) {
    if (!h || !location) return FALSE;
    release((Block *)location - 1);
    return TRUE;
}

void TOPLEVEL MemServe_Flush(MEMSERVE_LISTHANDLE h) {
    List *l = h;
    while (l && l->head.next != &l->head) release(l->head.next);
}

void TOPLEVEL MemServe_FlushTemp(MEMSERVE_LISTHANDLE h) {
    List *l = h;
    Block *b, *next;
    if (!l) return;
    for (b = l->head.next; b != &l->head; b = next) {
        next = b->next;
        if (b->temp) release(b);
    }
}

void TOPLEVEL MemServe_Permanent(MEMSERVE_LISTHANDLE h) {
    List *l = h;
    Block *b;
    if (!l) return;
    for (b = l->head.next; b != &l->head; b = b->next) b->temp = 0;
}

uint8 TOPLEVEL MemServe_DestroyList(MEMSERVE_LISTHANDLE h) {
    List *l = h;
    if (!l || l->head.next != &l->head) return FALSE;
    free(l);
    return TRUE;
}
