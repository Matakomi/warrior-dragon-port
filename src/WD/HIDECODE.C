// Callback routines for decoding data types

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DecodeS3M
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void * TOPLEVEL DecodeS3M (
        void * RawData,                 // Location of raw data from file
        uint32 DataSize,                // Size in bytes of the raw data
        uint32 Decoder,                 // ID of the decoder
        MEMSERVE_LISTHANDLE MemList     // Memory list to use with MemServe
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This decodes an s3m into memory.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        return ( DPLAY_s3mdecode (
                RawData,
                2,
                MemList
                ) );

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ReleaseS3M
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL ReleaseS3M (
        void * Data,                    // Location of converted data
        uint32 Decoder,                 // ID of the decoder
        MEMSERVE_LISTHANDLE MemList     // Memory list to use with MemServe
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This frees an s3m.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        freedam (
                Data,
                MemList
                );

}


