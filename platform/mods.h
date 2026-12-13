/* Replacement images, music and sounds read from the mods folder. */

/* File name (without extension) of the n-th entry of the game's data list. */
const char *Mods_Name(unsigned entry);

/* Path of the file that replaces `name`; `extensions` is "png|bmp|...".
   Returns 0 if there is none. */
int Mods_Find(const char *name, const char *extensions, char *path);

/* Reads an image of exactly width x height and converts it to the game's
   palette. Returns 0, leaving `pixels` alone, on failure. */
int Mods_LoadImage(const char *path, unsigned char *pixels, unsigned width, unsigned height,
                   const unsigned char *palette);

/* Reads an image of any size into the game's palette, 255 where it is clear.
   Free the result with free(); NULL if there is no such image. */
unsigned char *Mods_ReadImage(const char *path, unsigned *width, unsigned *height,
                              const unsigned char *palette);

/* Reads an image of exactly width x height keeping its own colors (0xRRGGBB). */
int Mods_LoadTrueColor(const char *path, unsigned *pixels, unsigned width, unsigned height);

/* Reads a 16x16 image as the 256 colors of the palette. */
int Mods_LoadPalette(const char *path, unsigned char *colors);

/* Writes an 8-bit bitmap as PNG; index `transparent` (or -1) gets alpha 0. */
int Mods_SavePng(const char *path, const unsigned char *pixels, unsigned width, unsigned height,
                 const unsigned char *palette, int transparent);

/* Maps in the format of the Tiled editor (.tmx, CSV layer). The tiles keep
   their position in the 16x16 tile set; 128 and above block walking. */
int Mods_LoadMap(const char *path, unsigned char *tiles, unsigned width, unsigned height);
int Mods_SaveMap(const char *path, const unsigned char *tiles, unsigned width, unsigned height,
                 const char *tileset);

/* Decodes a whole file to 16-bit stereo. Free the result with free(). */
short *Mods_LoadAudio(const char *path, unsigned rate, unsigned *frames);

/* A music file that replaces the song with data id `id`. */
void Mods_SetSong(unsigned id, short *samples, unsigned frames);
void Mods_StartSong(unsigned id, int resume);       /* id 0 = silence */
void Mods_MixSong(void *buffer, unsigned bytes, unsigned volume, unsigned full);

/* Sound effects can change length. */
void Mods_SetSoundSize(unsigned id, unsigned bytes);
unsigned Mods_SoundSize(unsigned id, unsigned original);

/* "" for the original saves, or "saves\\name\\". */
int Mods_File(void);                    /* the save file in use, 1 to 3 */
const char *Mods_SaveFolder(void);
/* Which of the three players' files (1..3) the logs belong to. */
void Mods_SetFile(int number);

void Mods_Log(const char *format, ...);             /* appends to mods.log */
