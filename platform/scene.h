/* What the game draws on a map, kept apart so that the HD-2D mode can build a
   3D scene from it. The game calls these; the flat picture is unchanged. */

/* Called before the map is drawn. `surface` is the map's tile set. */
void Scene_Map(const unsigned char *tiles, int width, int height, void *surface,
               int scroll_x, int scroll_y);

/* Called before a character is drawn; x and y are map pixels. */
void Scene_Sprite(void *surface, int source_x, int source_y, int x, int y);

/* Brackets the drawing of the map and characters. Everything drawn outside
   is interface (menus, dialogs) and stays on top of the 3D scene. */
void Scene_World(int drawing);
