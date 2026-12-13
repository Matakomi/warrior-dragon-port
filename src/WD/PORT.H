/* What the port adds to the game's own sources. */
#define BAGSIZE 10          /* slots in the bag */

/* What the innkeepers say in the morning: the game's own line, or, where the
   translation has lines of its own ("@wake 1" to "@wake 3"), one of those. */
static char * Port_WakeLine ( char * Original ) {

    static char * const Keys[3] = { "@wake 1", "@wake 2", "@wake 3" };
    char * Key = Keys[ GE2D_GetRandom () % 3 ];

    return strcmp ( T ( Key ), Key ) ? Key : Original;
}
