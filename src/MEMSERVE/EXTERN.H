// Header for modules using MemServe

#ifndef MEMSERVE_EXTERN_AlreadyDefined
#define MEMSERVE_EXTERN_AlreadyDefined


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// EXTERNAL INCLUDES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#include "..\cle\extern.h"


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DEFINITIONS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#define MEMSERVE_TEMP  1         // Flag for allocating temporary memory
#define MEMSERVE_FRAGMENTED 2    // Flag for allocating a fragmented block


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// TYPEDEFS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

typedef void * MEMSERVE_LISTHANDLE;
typedef uint32 MEMSERVE_BLOCK;
typedef uint32 MEMSERVE_POOL;


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void * TOPLEVEL MemServe_Allocate (
        MEMSERVE_LISTHANDLE UseMe,  // Which list to add the allocation to
        uint32 Size,                // The amount of bytes to allocate
        uint32 Align,               // The amount of bytes to align to (must be
                                    // 2^n where n is an integer)
        uint8 Flags                 // MEMSERVE_TEMP: Allocation is temporary
        );
uint8 TOPLEVEL MemServe_Free (
        MEMSERVE_LISTHANDLE UseMe,  // The list to get allocation info from
        void * Location             // Aligned location to deallocate
        );
void TOPLEVEL MemServe_Flush (
        MEMSERVE_LISTHANDLE UseMe   // List whose entries should be deallocated
        );
void TOPLEVEL MemServe_FlushTemp (
        MEMSERVE_LISTHANDLE UseMe   // List whose temporary entries should
                                    // be freed
        );
void TOPLEVEL MemServe_Permanent (
        MEMSERVE_LISTHANDLE UseMe   // List whose temporary entries should
                                    // be made permanent
        );
MEMSERVE_LISTHANDLE TOPLEVEL MemServe_CreateList ();
uint8 TOPLEVEL MemServe_DestroyList (
        MEMSERVE_LISTHANDLE CloseMe     // Handle of the list to close
        );


void TOPLEVEL MemServe_Initialize ();

MEMSERVE_POOL TOPLEVEL MemServe_AllocatePool (
        uint32 MinimumSize,     // Initial size of memory pool (also
                                // minimum size)
        uint32 IncrementSize    // Amount of space to add when there is
                                // no more space
        );
uint8 TOPLEVEL MemServe_FreePool (
        MEMSERVE_POOL Pool      // The handle of the pool to free
        );
MEMSERVE_BLOCK TOPLEVEL MemServe_AllocateBlock (
        MEMSERVE_POOL Pool,     // The handle of the pool to allocate the
                                // block within
        uint32 Size,            // Size of the block to allocate
        uint8 Flags             // Possible flags:
                                //  MEMSERVE_TEMP
                                //  MEMSERVE_FRAGMENTED
        );
MEMSERVE_BLOCK TOPLEVEL MemServe_AllocateBlockFix (
        MEMSERVE_POOL Pool,     // The handle of the pool to allocate the
                                // block within
        uint32 Size,            // Size of the block to allocate
        uint8 Flags,            // Possible flags:
                                //  MEMSERVE_TEMP
                                //  MEMSERVE_FRAGMENTED
        uint32 Pointers,        // The amount of (void **) parameters
                                // following
        ...                     // A series of void ** parameters that point
                                // to pointers that are to be fixed
        );
void TOPLEVEL MemServe_FreeBlock (
        MEMSERVE_POOL Pool,     // The handle of the pool that the block
                                // is within
        MEMSERVE_BLOCK Block    // The handle of the block to free
        );
void * TOPLEVEL MemServe_GetBlockAddress (
        MEMSERVE_POOL Pool,     // The handle of the pool that the block
                                // is within
        MEMSERVE_BLOCK Block    // The handle of the block to retrieve the
                                // address of
        );
void * TOPLEVEL MemServe_GetNextFragment (
        void * Fragment
                            // Address of the fragment to begin searching from
        );
void * TOPLEVEL MemServe_GetPrevFragment (
        void * Fragment
                            // Address of the fragment to begin searching from
        );
uint32 TOPLEVEL MemServe_GetFragmentSize (
        void * Fragment
                            // Address of the fragment to return the size of
        );
uint8 TOPLEVEL MemServe_ResizeBlock (
        MEMSERVE_POOL Pool,     // The handle of the pool that the block
                                // is within
        MEMSERVE_BLOCK Block,   // The handle of the block
        uint32 NewSize          // The new requested size of the block
        );
uint8 TOPLEVEL MemServe_TruncateBottom (
        MEMSERVE_POOL Pool,     // The handle of the pool that the block
                                // is within
        MEMSERVE_BLOCK Block,   // The handle of the block
        uint32 RemoveSize       // The amount of bytes to remove from the
                                // beginning of the block
        );
void * TOPLEVEL MemServe_AddFragment (
        void * LastFragment,
                                // The fragment that will precede the new
                                // fragment.  This address must be valid
                                // and the fragment must belong to a fragmented
                                // block.
        uint32 Size             // The size of the fragment to allocate
        );
void * TOPLEVEL MemServe_AddFragmentFix (
        void * LastFragment,
                                // The fragment that will precede the new
                                // fragment.  This address must be valid
                                // and the fragment must belong to a fragmented
                                // block.
        uint32 Size,            // The size of the fragment to allocate
        uint32 Pointers,        // The amount of (void **) parameters
                                // following
        ...                     // A series of void ** parameters that point
                                // to pointers that are to be fixed
        );
uint8 TOPLEVEL MemServe_RemoveFragment (
        void * Fragment         // The fragment that is to be removed
        );
uint32 TOPLEVEL MemServe_GetBlockSize (
        MEMSERVE_POOL Pool,     // The handle of the pool that the block is
                                // within
        MEMSERVE_BLOCK Block    // The handle of the block
        );
uint8 TOPLEVEL MemServe_GetBlockData (
        MEMSERVE_POOL Pool,     // The handle of the pool that the block is
                                // within
        MEMSERVE_BLOCK Block,   // The handle of the block to copy from
        uint32 Offset,          // The offset within the block to begin copying
                                // from
        uint32 Size,            // The amount of bytes to copy
        void * Data             // The address to write the data that was found
                                // in the block
        );
uint8 TOPLEVEL MemServe_SetBlockData (
        MEMSERVE_POOL Pool,     // The handle of the pool that the block is
                                // within
        MEMSERVE_BLOCK Block,   // The handle of the block to copy to
        uint32 Offset,          // The offset within the block to begin copying
                                // to
        uint32 Size,            // The amount of bytes to copy
        void * Data             // The address of the data to write to the
                                // block
        );
void TOPLEVEL MemServe_OptimizePool (
        MEMSERVE_POOL Pool,     // The handle of the pool to optimize
        uint32 MaxMoves         // The maximum amount of fragments to move
                                // (0 = no limit)
        );
void TOPLEVEL MemServe_PermanentPool (
        MEMSERVE_POOL Pool      // The handle of the pool whose entries
                                // are to be made permanent
        );
void TOPLEVEL MemServe_FlushTempPool (
        MEMSERVE_POOL Pool      // The handle of the pool whose temporary
                                // entries are to be freed
        );
void TOPLEVEL MemServe_ReportPoolState (
        MEMSERVE_POOL Pool      // The handle of the pool whose state is to
                                // be reported
        );


#endif
