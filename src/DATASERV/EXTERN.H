// Header file to be used by C programs using DATASERV


#ifndef DATASERV_EXTERN_AlreadyDefined
#define DATASERV_EXTERN_AlreadyDefined

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DEFINITIONS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#define DATASERV_RAWDCD         0
#define DATASERV_PCXDCD         1
#define DATASERV_PCXDCDPRECONV  2
#define DATASERV_JPGDCD         3
#define DATASERV_JPGDCDPRECONV  4
#define DATASERV_CUSTOMDCD      5

#define DATASERV_EOL            0
#define DATASERV_ResourceSRC    1
#define DATASERV_FileSRC        2
#define DATASERV_ASYNC          64


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// TYPEDEFS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CALLBACK FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

typedef void * TOPLEVEL DATASERV_CBDecoder (
        void * RawData,                 // Location of raw data from file
        uint32 DataSize,                // Size in bytes of the raw data
        uint32 Decoder,                 // ID of the decoder
        MEMSERVE_LISTHANDLE MemList     // Memory list to use with MemServe
        );

typedef void TOPLEVEL DATASERV_CBRelease (
        void * Data,                    // Location of converted data
        uint32 Decoder,                 // ID of the decoder
        MEMSERVE_LISTHANDLE MemList     // Memory list to use with MemServe
        );



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// STRUCTURES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

typedef struct {
        uint8 Source;
        char Name[64];
        uint32 FirstByte;
        uint32 Size;
        uint32 Decoder;
        uint32 Type;
        uint32 ID;
        void * Location;
        uint32 Reserved[5];
        } DATASERV_List;        // Description of a data element

typedef struct {
        DATASERV_CBDecoder * CBDecoder;
        DATASERV_CBRelease * CBRelease;
        } DATASERV_Decoder;     // Description of a custom decoder




// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL DATASERV_Initialize ( void );


uint8 TOPLEVEL DATASERV_InitList (
        DATASERV_List * List            // A list of data files or elements
        );

void TOPLEVEL DATASERV_InitDecoders (
        DATASERV_Decoder * Decoders     // A list of decoder definitions
        );

void TOPLEVEL DATASERV_UnInit ();

void TOPLEVEL DATASERV_Flush ();

uint8 TOPLEVEL DATASERV_ChangeData (
        uint32 Type,                // Type of data to reorganize
        uint8 Amount,               // Amount of entries following
        ...                         // Series of uint32's describing which
                                    // data elements are needed in memory
        );

uint8 TOPLEVEL DATASERV_LoadData (
        uint32 Type,                // Type of data to load
        uint8 Amount,               // Amount of entries following
        ...                         // Series of uint32's describing which
                                    // data elements should be added to memory
        );

void TOPLEVEL DATASERV_FreeData (
        uint32 Type,                // Type of data to free
        uint8 Amount,               // Amount of entries following
        ...                         // Series of uint32's describing which
                                    // data elements should be freed
        );

void * TOPLEVEL DATASERV_GetPointer (
        uint32 Type,                    // Type of data
        uint32 ID                       // ID number of data element
        );

void * TOPLEVEL DATASERV_LoadDirect (
        uint8 Source,           // Source type
        char * Name,            // Name of resource
        uint32 FirstByte,       // First byte to load if source is file
        uint32 Size,            // Size of resource (0 = to end of file)
        uint32 Decoder,         // Identifies how to decode the data
        uint32 * awpID          // Pointer to 5 uint32's to fill out with
                                // information about how to free the data
        );

void TOPLEVEL DATASERV_FreeDirect (
        void * Data,        // Pointer to data to free
        uint32 * ID,        // 5 uint32's that identify how to free the data
        uint32 Decoder      // Identifies the decoder used when loading
        );

void * TOPLEVEL DATASERV_Decode (
        void * Data,                // Data to decode
        uint32 Size,                // Size of data pointed to by Data
        uint32 Decoder              // Identifies the decoder used
        );

void TOPLEVEL DATASERV_FreeDecoded (
        void * Data,                // Decoded data to free
        uint32 Decoder              // Identifies the decoder used
        );

void TOPLEVEL DATASERV_WaitForLoad (
        uint32 Type,                    // Type of data
        uint32 ID                       // ID number of data element
        );

#endif
