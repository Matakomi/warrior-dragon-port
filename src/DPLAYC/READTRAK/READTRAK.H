

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// INCLUDED FILES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

// Included H files



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GLOBAL VARIABLES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 *  TrackPointer[256];         // Pointers to next event for 256 tracks
track * TrackData[256];             // Pointers to actual track info
uint32   TrackTicksLeft[256];       // Ticks before next event for 256 tracks
uint32   TrackRowsLeft[256];        // Rows before next event for 256 tracks

sint32 TicksLeft;                   // Ticks left this row

struct {
    uint32 Process;                 // Highest track count for processing
    uint32 Decrease;                // Highest track count for decreasing
    } TrackFast;                    // Highest track counts

// TrackPointer points to the portion of the next event after the "delta time".

// Events are always timed like this:  ROW:TICK  Where ROW=Speed*6.  If the
// tick field is larger than the ticks in a row, then the event is truncated
// to occur at exactly the start of the next row.


