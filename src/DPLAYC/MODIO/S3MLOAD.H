
// This is the header file for S3MLOAD.C


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// STRUCTURE DEFINITIONS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

// These are the definitions of format structures.

#pragma pack (push)
#pragma pack (1)

struct primaryheader {
        uint8 SNAME[50];
        uint8 CRET[6];
        uint8 CN[50];
        uint8 EOT[3];
        uint8 DTMIC[4];
        uint8 VID[2];
        };

struct songvariables {
        WORD OID;
        void * PNO;
        WORD AVB;
        uint8 IMV;
        uint8 IGV;
        uint8 IVF;
        WORD IS;
        uint32 IT;
        uint8 IPS;
        WORD RO;
        uint8 F1;
        uint8 F2;
        uint8 F3;
        uint8 F4;
        uint8 F5;
        WORD SOL;
        uint8 AT;
        uint8 IMP[16];
        WORD IMB[16];
        uint32 LPLM;
        uint32 UPLM;
        uint8 * PITV;
        uint8 * PITP;
        uint8 * PTS;
        WORD * POL;
        uint8 * PCMM;
        };

struct sample {
        WORD OID;
        void * PNO;
        WORD AVB;
        WORD SN;
        void * PRSD;
        WORD SDF;
        uint8 DV;
        uint32 LS;
        uint32 LBGN;
        uint32 LEND;
        uint32 SLB;
        uint32 SLE;
        uint32 PHZ;
        WORD VS;
        WORD VD;
        uint8 VWT;
        WORD VR;
        uint8 DPP;
        uint8 FNAME[32];
        uint8 SNAME[32];
        uint8 GV;
        };

struct track {
        WORD OID;
        void * PNO;
        WORD AVB;
        WORD APN;
        uint8 TNP;
        uint8 * PTED;
        uint32 STED;
        };

struct globaleffect {
        WORD OID;
        void * PNO;
        WORD AVB;
        WORD ED;
        WORD AM;
        uint8 F;
        VOID * PMI;
        };

struct effectmodule {
        WORD TM;
        uint8 AA;
        uint8 F;
        WORD MTWT;
        uint32 RTS;
        WORD ATT[];
        };

#pragma pack (pop)



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 * DPLAY_s3mload (
        uint8 * s3mfilename,     // Pointer to null terminated filename
        uint8 sbgusemulation,    // 0 = Emulate ST3 with an SB
                                // 1 = Emulate ST3 with a GUS
                                // 2 = Emulate "ideal" mode
        MEMSERVE_LISTHANDLE MemList     // Memory list for allocations
        );

void freeslot (
        uint32 slotno,                   // Slot number to free
        MEMSERVE_LISTHANDLE MemList     // Memory list for allocations
        );

uint8 * DPLAY_s3mdecode (
        uint8 * s3mimage,        // Pointer to loaded S3M image
        uint8 sbgusemulation,    // 0 = Emulate ST3 with an SB
                                // 1 = Emulate ST3 with a GUS
                                // 2 = Emulate "ideal" mode
        MEMSERVE_LISTHANDLE MemList     // Memory list for allocations
        );


