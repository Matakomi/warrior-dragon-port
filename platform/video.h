/* Draws the finished frame with Direct3D 11 so that screen effects can be
   shaders. The caller falls back to plain GDI if this fails. */
#include <windows.h>
#include "settings.h"
#include "hd2d.h"

/* `frame` is width x height 32-bit pixels, shown in `area` of the window. */
int Video_Present(HWND window, const unsigned *frame, int width, int height,
                  const RECT *area, const VideoSettings *settings);

/* The game's own pixel grid, for scanlines and bloom: the frame given to
   Video_Present may be finer (OpenDyslexic). */
void Video_SetCells(int width, int height);

/* The same for the HD-2D view of a town. */
int Video_PresentScene(HWND window, const Scene *scene, const SceneLook *look,
                       const unsigned *palette, const unsigned *ui, const RECT *area,
                       const VideoSettings *settings);

/* Releases everything, so that another window can be used. */
void Video_Shutdown(void);

/* Saves what the next Video_Present shows, as a BMP (used by tests). */
void Video_Capture(const char *path);
