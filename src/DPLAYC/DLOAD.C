// Various data pertaining to the loaded DAMs  (DLOAD.C)


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GLOBAL VARIABLES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


void * slot[16];        // main pointers for 16 slots (0=empty)


// slots to read from for the supported commands
uint8 ReadCMDMapBuffer[SupportedCommands];

// Pointer to the write CMD buffer..  If zero, no commands write to memory
uint8 * WriteCMDMapBuffer;               // Pointer to write buffer

// Pointers within the write CMD buffer for the supported commands.  If any
// are zero, then they write to no slots.
uint8 * WriteCMDMapRef[SupportedCommands];

primaryheader * headerptr;      // Pointer to header
songvariables * variablesptr;   // Pointer to song variables
instrument ** instlistptr;      // Pointer to instrument list in main pointers
sample ** samplistptr;          // Pointer to sample list in main pointers
track ** tracklistptr;          // Pointer to track list in main pointers
globaleffect ** globefflistptr; // Pointer to global effects in main pointers
globaleffectsdefaults ** globeffdefptr;  // Pointer to global effects defaults

uint32 instamount;               // Amount of instruments stored
uint32 sampamount;               // Amount of samples stored
uint32 trackamount;              // Amount of tracks stored
uint32 globeffamount;            // Amount of global effects stored

// --------------------------------------------------------------
// global effects input buffers

// Amount of specific global module input buffers
uint32 globeffsibnum;

// Pointer to the specific global module input buffer info
uint8 * globeffsibptr;

// pointer array in globeffsibptr = globeffsibptr
// effect owner array in globeffsibptr = globeffsibptr + globeffsibnum * 4
// module owner array in globeffsibptr = globeffsibptr + globeffsibnum * 6
// flags array in globeffsibptr = globeffsibptr + globeffsibnum * 7
