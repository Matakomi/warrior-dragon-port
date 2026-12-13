// Header file for INSTDATA.C


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


void * TOPLEVEL GE2D_AllocateInstanceData (
        uint32  Size
        );

void TOPLEVEL GE2D_FreeInstanceData (
        void * Instance
        );

void TOPLEVEL GE2D_InstantiateData (
        void * Data,
        uint32 Size
        );


