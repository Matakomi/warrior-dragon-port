// Header for HIDECODE.C

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


void * TOPLEVEL DecodeS3M (
        void * RawData,                 // Location of raw data from file
        uint32 DataSize,                // Size in bytes of the raw data
        uint32 Decoder,                 // ID of the decoder
        MEMSERVE_LISTHANDLE MemList     // Memory list to use with MemServe
        );

void TOPLEVEL ReleaseS3M (
        void * Data,                    // Location of converted data
        uint32 Decoder,                 // ID of the decoder
        MEMSERVE_LISTHANDLE MemList     // Memory list to use with MemServe
        );


