// This is the header that includes file format structures.


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// STRUCTURES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#pragma pack (push)
#pragma pack (1)



typedef struct {
        uint8 SNAME[50];
        uint8 CRET[6];
        uint8 CN[50];
        uint8 EOT[3];
        uint8 DTMIC[4];
        uint8 VID[2];
        } primaryheader;

typedef struct {
        uint16 OID;
        void * PNO;
        uint16 AVB;
        uint8 IMV;
        uint8 IGV;
        uint8 IVF;
        uint16 IS;
        uint32 IT;
        uint8 IPS;
        uint16 RO;
        uint8 F1;
        uint8 F2;
        uint8 F3;
        uint8 F4;
        uint8 F5;
        uint16 SOL;
        uint8 AT;
        uint8 IMP[16];
        uint16 IMB[16];
        uint32 LPLM;
        uint32 UPLM;
        uint8 * PITV;
        uint8 * PITP;
        uint8 * PTS;
        uint16 * POL;
        uint8 * PCMM;
        } songvariables;

typedef struct {
        uint16 TM;
        uint8 AA;
        uint8 F;
        uint16 MTWT;
        uint32 RTS;
        uint16 ATT[];
        } effectmodule;

typedef struct {
        uint16 AM;
//        effectmodule EM[];
        } localeffect;

typedef struct {
        uint16 Value;
        uint16 Tick;
        } envelopenode;

typedef struct {
        uint8 EF;
        uint8 ENEA;
        uint8 ELBN;
        uint8 ELEN;
        uint8 ESLBN;
        uint8 ESLEN;
        envelopenode * PEN;
        uint16 ATA;
        } envelope;

typedef struct {
        uint8 ListSize;
        envelope Envelope[];
        } envelopelist;

typedef struct {
        uint8 ListSize;
        struct {
                uint16 Sample;
                uint8 Pitch;
                } SP[];
        } SPL;

typedef struct {
        uint8 Repetitions;
//        SPL SPList[];
        } SPLROW;

typedef struct {
        uint16 OID;
        void * PNO;
        uint16 AVB;
        uint16 INM;
        uint8 NEA;
        uint16 FOS;
        uint8 PPS;
        uint8 PPCN;
        uint8 IV;
        uint8 DPP;
        uint8 RVV;
        uint8 RPV;
        uint32 TT;
        uint8 DOMC;
        uint8 DOMP;
        uint16 DOMB;
        uint8 FNAME[32];
        uint8 INAME[32];
        envelopelist * PEI;
        SPL * PRMT;
        localeffect * PEMI;
        SPL * SPLArray[128];
        } instrument;

typedef struct {
        uint16 OID;
        void * PNO;
        uint16 AVB;
        uint16 SN;
        void * PRSD;
        uint16 SDF;
        uint8 DV;
        uint32 LS;
        uint32 LBGN;
        uint32 LEND;
        uint32 SLB;
        uint32 SLE;
        uint32 PHZ;
        uint16 VS;
        uint16 VD;
        uint8 VWT;
        uint16 VR;
        uint8 DPP;
        uint8 FNAME[32];
        uint8 SNAME[32];
        uint8 GV;
        } sample;

typedef struct {
        uint16 OID;
        void * PNO;
        uint16 AVB;
        uint16 APN;
        uint8 TNP;
        uint8 * PTED;
        uint32 STED;
        } track;

typedef struct {
        uint16 OID;
        void * PNO;
        uint16 AVB;
        uint8 TS[50];
        uint8 C[64];
        uint32 LEN;
        uint16 LOM;
        uint8 * PMD;
        } extendedtextinfo;

typedef struct {
        uint16 OID;
        void * PNO;
        uint16 AVB;
        uint16 TP;
        uint8 TS;
        uint8 * PD;
        } themepalette;


typedef struct {
        uint16 OID;
        void * PNO;
        uint16 AVB;
        uint16 ED;
        uint16 AM;
        uint8 F;
        effectmodule * PMI;
        } globaleffect;


typedef struct {
        uint16 OID;
        void * PNO;
        uint16 AVB;
        uint8 AT;
        uint16 * PMPM;
        } portmap;

typedef struct {
        uint16 OID;
        void * PNO;
        uint16 AVB;
        uint8 AT;
        void * PMI;
        } globaleffectsdefaults;

typedef struct {
        primaryheader * PrimaryHeader;
        songvariables * SongVariables;
        uint32 InstrumentAmount;
        uint32 SampleAmount;
        uint32 TrackAmount;
        uint32 GEAmount;
        void * ObjectPointer[];
        } mainpointers;


#pragma pack (pop)

