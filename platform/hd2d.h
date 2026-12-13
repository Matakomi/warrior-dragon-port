/* HD-2D mode: the town as a 3D scene with the original art. */

#define HD2D_SPRITES 64

typedef struct {
    int x, y;                       /* map pixels */
    unsigned char pixels[256];      /* 16x16, palette indices */
} SceneSprite;

typedef struct {
    int valid;                      /* a town map was drawn on this page, for HD-2D */
    int outdoor;                    /* town or world map: it has weather */
    int fresh;                      /* the map was drawn in this frame */
    float storm;                    /* 0 dry .. 1 the worst of it */
    float shower;                   /* a passing sun shower, 0..1 */
    int width;                      /* of the flat frame, 320 or wider */
    int map_width, map_height;
    unsigned char tiles[256 * 256];
    unsigned char tileset[256 * 256];
    int scroll_x, scroll_y;
    int sprite_count;
    SceneSprite sprites[HD2D_SPRITES];
    unsigned char transparent;      /* sprite background index */
} Scene;

typedef struct {
    int camera, blur, bloom, vignette, clouds;     /* 0..100 */
    float rain, flash;                             /* 0..1 */
    float shower;                                  /* rain with the sun out, 0..1 */
    int ui_scale;           /* how much finer than the game the interface is */
} SceneLook;

#ifdef HD2D_NEEDS_D3D
#include <d3d11.h>
/* Draws `scene` into `target` inside `area`; `ui` is the interface, width x
   200 BGRA with alpha. Returns FALSE if Direct3D refused something. */
int HD2D_Draw(ID3D11Device *device, ID3D11DeviceContext *context, ID3D11RenderTargetView *target,
              const RECT *area, const Scene *scene, const SceneLook *look, const unsigned *palette,
              const unsigned *ui);
void HD2D_Release(void);
#endif
