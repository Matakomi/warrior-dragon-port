/* Widescreen: the game keeps drawing in 320x200 coordinates, centered in a
   wider frame. Code that wants to use the sides asks for the margin. */
int Screen_Margin(void);            /* extra columns on each side, 0 in 4:3 */
void Screen_FillSides(unsigned char color);
