
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// TYPEDEFS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


// DMX (Dynamic Matrix) related variables:

// Structure which describes an array dimension size
typedef struct {
    uint32 Size;        // The expected size of the array
    uint32 DataSize;    // The actual size of the memory allocated for the array
    } DMX_ArraySize;

// Array types
#define DMX_EOLL        0
#define DMX_SINGLEARRAY 1
#define DMX_DOUBLEARRAY 2
#define DMX_TRIPLEARRAY 3

// Element types
#define DMX_byte        1
#define DMX_word        2
#define DMX_dword       4
#define DMX_POINTER     4
#define DMX_qword       8

// This is always found as the first entry in the list
typedef struct {
    DMX_ArraySize * SizeX;
    } DMX_Header;

// This denotes the end of a linked list
typedef struct {
    uint8 ArrayType;            // DMX_EOLL
    } DMX_End;

// This is used for determining the type of the current node
typedef struct {
    uint8 ArrayType;
    } DMX_Type;

// This is used to describe a single-dimensional array
typedef struct {
    uint8 ArrayType;            // DMX_SINGLEARRAY
    uint8 ElementType;
    void ** ArrayPtrLoc;        // Location of the pointer to the array data
    } DMX_Single;

// This is used to describe a two-dimensional array
typedef struct {
    uint8 ArrayType;            // DMX_DOUBLEARRAY
    uint8 ElementType;
    DMX_ArraySize * SizeY;
    void ** ArrayPtrLoc;        // Location of the pointer to the array data
    } DMX_Double;

// This is used to describe a three-dimensional array
typedef struct {
    uint8 ArrayType;             // DMX_TRIPLEARRAY
    uint8 ElementType;
    DMX_ArraySize * SizeY;
    DMX_ArraySize * SizeZ;
    void ** ArrayPtrLoc;        // Location of the pointer to the array data
    } DMX_Triple;

// This union is used to make lists using the preceeding structures.  Header must always be first.
typedef union {
    DMX_Header      Header;
    DMX_Single      Single;
    DMX_Double      Double;
    DMX_Triple      Triple;
    DMX_Type        Type;
    } DMX_Description;



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

// From DMXLOW.C

uint32 DMX_GetSize (
        DMX_Description * UseMe,    // DMX to seek up
        uint8 Mode                  // bit 0:  0= Get Size      1= Get DataSize
        );


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// LANGUAGE EXTENSIONS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#define Align32( Address, Boundary )            \
        Address = (uint32)(((uint32)Address + (Boundary-1)) & ~(Boundary-1))

#define AlignPtr( Address, Boundary )            \
        Address = (void *)(((uint32)Address + (Boundary-1)) & ~(Boundary-1))



