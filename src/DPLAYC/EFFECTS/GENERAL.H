
// Header file for GENERAL.C

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void GMCopyThrough (
        uint32 SamplesToProcess,    // Amount of samples to process
        uint32 GM,                  // Number ID of General Module
        internalmodule * Module     // Points to internal module to act on
        );

void GMOutput (
        uint32 SamplesToProcess,    // Amount of samples to process
        uint32 GM,                  // Number ID of General Module
        internalmodule * Module     // Points to internal module to act on
        );

void GMVolume (
        uint32 SamplesToProcess,    // Amount of samples to process
        uint32 GM,                  // Number ID of General Module
        internalmodule * Module     // Points to internal module to act on
        );



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GLOBAL VARIABLES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

struct {
        union {
            void * Interlaced;  // Location to output l/r interlaced data to
            void * Left;        // Location to output left side to
        };
        void * Right;           // Location to output right side to
        } GMOutputLocation;

void ( *GMTable[] ) (
        uint32 SamplesToProcess,    // Amount of samples to process
        uint32 GM,                  // Number ID of General Module
        internalmodule * Module     // Points to internal module to act on
        ) = {
            GMCopyThrough,
            GMOutput,
            GMVolume
        };


