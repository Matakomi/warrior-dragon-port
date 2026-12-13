
// This is the file for loading an .IT into memory as a .DAM.


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DPLAY_ITLoad
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void * DPLAY_ITLoad (
        uint8 * FileName,                // Pointer to null terminated filename
        MEMSERVE_LISTHANDLE MemList     // Memory list for allocations
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This will load a .IT module in memory and convert it to a .DAM.


        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        #pragma pack (push)
        #pragma pack (1)


        uint32 FileHandle;          // File handle of the .IT

        struct {
                uint8   ID[4];
                uint8   SongName[26];
                uint8   PHiligt;
                uint16  OrdNum;
                uint16  InsNum;
                uint16  SmpNum;
                uint16  PatNum;
                uint16  Cwtv;
                uint16  Cmwt;
                uint16  Flags;
                uint16  Special;
                uint8   GV;
                uint8   MV;
                uint8   IS;
                uint8   IT;
                uint8   Sep;
                uint8   PWD;
                uint16  MsgLgth;
                uint32  MessageOffset;
                uint32  Reserved;
                uint8   ChannelPan[64];
                uint8   ChannelVol[64];
                uint8 * Order[];
                } * ITHeader;       // Header of the IT

        struct {
                uint8   ID[4];
                uint8   FileName[12];
                uint8   PlaceHolder1;
                uint8   NNA;
                uint8   DCT;
                uint8   DCA;
                uint16  FadeOut;
                uint8   PPS;
                uint8   PPC;
                uint8   GbV;
                uint8   DfP;
                uint8   RV;
                uint8   RP;
                uint16  TrkVers;
                uint8   NoS;
                uint8   PlaceHolder2;
                uint8   InstrumentName[26];
                uint8   IFC;
                uint8   IFR;
                uint8   MCh;
                uint8   MPr;
                uint16  MIDIBnk;
                struct {
                        uint8   Note;
                        uint8   Pitch;
                        } NSKTable[120];
                struct {
                        uint8   Flg;
                        uint8   Num;
                        uint8   LpB;
                        uint8   LpE;
                        uint8   SLB;
                        uint8   SLE;
                        struct {
                                uint8   Y;
                                uint16  Tick;
                                } Node[25];
                        } Envelope[3];
                } * ITInstrument;

        struct {
                uint8   ID[4];
                uint8   FileName[12];
                uint8   PlaceHolder1;
                uint8   GvL;
                uint8   Flg;
                uint8   Vol;
                uint8   SampleName[26];
                uint8   Cvt;
                uint8   DfP;
                uint32  Length;
                uint32  LoopBegin;
                uint32  LoopEnd;
                uint32  C5Speed;
                uint32  SusLoopBegin;
                uint32  SusLoopEnd;
                uint32  SamplePointer;
                uint8   ViS;
                uint8   ViD;
                uint8   ViR;
                uint8   ViT;
                } * ITSample;

        uint32 * ITPointerList;

        uint32 MainPointersSize;

        mainpointers * MainPointers;
        primaryheader * PrimaryHeader;
        songvariables * SongVariables;
        instrument ** Instrument;
        sample ** Sample;
        track ** Track;
        globaleffect ** GlobalEffect;
        envelope * Envelope;
        envelopenode * EnvelopeNode;
        SPLR * SPLRow;

        uint32 BlockSize;       // For predicting the size of a memory block

        static WORD ITCMDMap []={1,36,3,37,38,39,2,40,53,1,41,1,42,1,46,
                1,47,1,48,1,49,1,50,1,51,1,52,1,55,1,57,1,36,3,37,38,39,2,
                40,53,1,41,1,42,1,46,1,47,1,48,1,49,1,50,1,51,1,52,1,55,1,57};

        uint32 Count;           // General loop counter
        uint32 Count2;          // General loop counter
        uint32 Count3;          // General loop counter


        #pragma pack (pop)

        // АБВллллллллллллл CODE лллллллллллллВБА


        // ллл Open the .IT file ллл

        CB_OpenFile (
                FileName,
                &FileHandle
                );


        // ллл Load in the .IT header ллл

        ITHeader = MemServe_Allocate (
                MemList,
                sizeof ( ITHeader ),
                4,
                TRUE
                );

        if ( ITHeader == NULL ) {
            CB_CloseFile ( FileHandle );
            MemServe_FlushTemp ( MemList );
            return 0;
        }

        CB_LoadFile (
                ITHeader,
                0,
                FileHandle,
                sizeof ( ITHeader )
                );


        // ллл Create "main pointers" portion of DAM based on dimensions ллл

        MainPointersSize = sizeof ( mainpointers );
        MainPointersSize += sizeof ( void * ) * InsNum;
        MainPointersSize += sizeof ( void * ) * SmpNum;
        MainPointersSize += sizeof ( void * ) * 64 * PatNum;
        MainPointersSize += sizeof ( void * );      // Global Effects Default

        MainPointers = MemServe_Allocate (
                MemList,
                MainPointersSize,
                4,
                TRUE
                );

        if ( MainPointers == NULL ) {
            CB_CloseFile ( FileHandle );
            MemServe_FlushTemp ( MemList );
            return 0;
        }

        MainPointers->InstrumentAmount = InsNum;
        MainPointers->SampleAmount = SmpNum;
        MainPointers->TrackAmount = 64 * PatNum;
        MainPointers->GEAmount = 1;

        Instrument = &MainPointers->ObjectPointer[0];
        Sample = &MainPointers->ObjectPointer[ InsNum ];
        Track = &MainPointers->ObjectPointer[ InsNum + SmpNum ];
        GlobalEffect = &MainPointers->ObjectPointer[ InsNum + SmpNum + (64*PatNum) ];


        // ллл Create "primary header" ллл

        PrimaryHeader = MemServe_Allocate (
                MemList,
                sizeof ( primaryheader ),
                4,
                TRUE
                );

        if ( PrimaryHeader == NULL ) {
            CB_CloseFile ( FileHandle );
            MemServe_FlushTemp ( MemList );
            return 0;
        }

        MainPointers->PrimaryHeader = PrimaryHeader;

        ZeroMemory ( PrimaryHeader );


        // Copy title

        memcpy ( PrimaryHeader->SNAME, ITHeader->SongName, 26 );


        // ллл Create "song variables" ллл

        SongVariables = MemServe_Allocate (
                MemList,
                sizeof ( songvariables ) + ( 64 * 3 ) + ( OrdNum * 2 ) + sizeof ( ITCMDMap ),
                4,
                TRUE
                );

        if ( SongVariables == NULL ) {
            CB_CloseFile ( FileHandle );
            MemServe_FlushTemp ( MemList );
            return 0;
        }

        MainPointers->SongVariables = SongVariables;

        ZeroMemory ( SongVariables );

        SongVariables->IMV = ITHeader->MV;
        SongVariables->IGV = ITHeader->GV;
        SongVariables->IVF = 0x80;
        SongVariables->IS = ITHeader->IS;
        SongVariables->IT = ITHeader->IT;
        SongVariables->IPS = ITHeader->Sep;
        SongVariables->RO = 0;
        SongVariables->F1 = 32;
        SongVariables->F2 = 8;
        SongVariables->F3 = 16+32+64;
        SongVariables->F4 = 0;

        if ( ITHeader->Flags & 1 ) {

            // Stereo
            SongVariables->F3 |= 1;
        }

        if ( ITHeader->Flags & 4 ) {

            // Instruments
            SongVariables->F3 |= 2;

        } else {

            // Samples
            SongVariables->F3 |= 4;
        }

        if ( ITHeader->Flags & 8 ) {

            // Linear slides
            SongVariables->F1 |= 4;
        }

        if ( ITHeader->Flags & 16 ) {

            // Old Effects
            SongVariables->F2 |= 1;
            SongVariables->F1 |= 1;

        } else {

            // IT mode
            SongVariables->F1 |= 2;
            SongVariables->F4 |= 1;
        }

        if ( ITHeader->Flags & 32 ) {

            // New Gxx

        } else {

            // Old Gxx
            SongVariables->F2 |= 16 + 32;

        }

        SongVariables->SOL = OrdNum;
        SongVariables->AT = 63;
        memset ( &SongVariables->IMP, 255, 16 );
        SongVariables->LPLM = 0;
        SongVariables->UPLM = -1;
        SongVariables->PITV = &SongVariables[1];
        SongVariables->PITP = &SongVariables->PITV[64];
        SongVariables->PTS = &SongVariables->PITP[64];
        SongVariables->POL = &SongVariables->PTS[64];
        SongVariables->PCMM = &SongVariables->POL [ OrdNum ] ;

        // Copy initial track volumes, panning position and status

        for ( Count = 0 ; Count < 64 ; Count++ ) {

            SongVariables->PITV[Count] = ITHeader->ChannelVol[Count] * 2;
            SongVariables->PITP[Count] = ITHeader->ChannelPan[Count] * 2;
            SongVariables->PTS[Count] = 16;

            if ( ITHeader->ChannelPan[Count] & 128 ) {

                SongVariables->PTS[Count] |= 32;
            }

        }

        // Copy order list

        for ( Count = 0 ; Count < OrdNum ; Count++ ) {

            SongVariables->POL[Count] = ITHeader->Order[Count];

            if ( SongVariables->POL[Count] >= 254 ) {

                SongVariables->POL[Count] += 65534 - 254;
            }

        }

        // Copy command memory map

        memcpy (
                SongVariables->PCMM,
                &ITCMDMap,
                sizeof ( ITCMDMap )
                );


        // ллл Import instruments ллл

        if ( InsNum > 0 ) {

            // Load the list of instruments

            ITPointerList = MemServe_Allocate (
                    MemList,
                    4 * InsNum;
                    4,
                    TRUE
                    );

            if ( ITPointerList == NULL ) {
                CB_CloseFile ( FileHandle );
                MemServe_FlushTemp ( MemList );
                return 0;
            }

            CB_LoadFile (
                    ITPointerList,
                    0xC0 + OrdNum,
                    FileHandle,
                    4 * InsNum
                    );


            // Allocate space for an instrument

            ITInstrument = MemServe_Allocate (
                    MemList,
                    sizeof ( ITInstrument );
                    4,
                    TRUE
                    );

            if ( ITInstrument == NULL ) {
                CB_CloseFile ( FileHandle );
                MemServe_FlushTemp ( MemList );
                return 0;
            }




            // Calculate size required for all instruments

            BlockSize = sizeof ( instrument );
            BlockSize += sizeof ( envelope ) * 3 + sizeof ( envelopelist );
            BlockSize += sizeof ( envelopenode ) * 75;
            BlockSize += sizeof ( localeffect );
            BlockSize += 4 * 128;

            Instrument[0] = MemServe_Allocate (
                    MemList,
                    BlockSize * InsNum,
                    4,
                    TRUE
                    );

            if ( Instrument[0] == NULL ) {
                CB_CloseFile ( FileHandle );
                MemServe_FlushTemp ( MemList );
                return 0;
            }


            // Import each instrument

            for ( Count = 0 ; Count < InsNum ; Count++ ) {

                // Set pointer to this instrument

                Instrument[Count] = Instrument[0] + ( BlockSize * Count );


                // Load the instrument

                CB_LoadFile (
                        ITInstrument,
                        ITPointerList[Count],
                        FileHandle,
                        sizeof ( *ITInstrument )
                        );


                // Import values

                ZeroMemory ( Instrument[Count] );

                Instrument[Count]->INM = Current;

                if ( ITInstrument->NNA == 0 ) { Instrument[Count]->NEA = 0xF0; }
                if ( ITInstrument->NNA == 1 ) { Instrument[Count]->NEA = 0xFF; }
                if ( ITInstrument->NNA == 2 ) { Instrument[Count]->NEA = 0xFA; }
                if ( ITInstrument->NNA == 3 ) { Instrument[Count]->NEA = 0xF5; }

                Instrument[Count]->FOS = ITInstrument->FadeOut << 8;
                Instrument[Count]->PPS = ITInstrument->PPS << 1;
                Instrument[Count]->PPCN = ITInstrument->PPC;
                Instrument[Count]->IV = ITInstrument->GbV;
                Instrument[Count]->DPP = ITInstrument->DfP;
                Instrument[Count]->RVV = ((uint32)ITInstrument->RV << 7) / 100;
                Instrument[Count]->RPV = 0;
                Instrument[Count]->TT = 0;
                Instrument[Count]->DOMC = 16;
                Instrument[Count]->DOMP = 128;

                memcpy (
                        &Instrument[Count]->FNAME,
                        &ITInstrument->FileName,
                        12
                        );

                memcpy (
                        &Instrument[Count]->INAME,
                        &ITInstrument->InstrumentName,
                        26
                        );
                Instrument->PEI = Instrument[Count] + 1;
                Instrument->PRMT = (uint8 *)(Instrument[Count]->PEI) + sizeof ( envelopelist ) + sizeof (envelope) * 3 + sizeof ( envelopenode ) * 75;
                Instrument->PEMI = (uint8 *)(Instrument[Count]->PRMT) + (4 * 128);


                // Import Envelopes

                Instrument[Count]->PEI->ListSize = 3;
                EnvelopeNode = Instrument[Count]->PEI->Envelope[3];

                for ( Count2 = 0 ; Count2 < 3 ; Count2++ ) {

                    Envelope = Instrument[Count]->PEI->Envelope[Count2]

                    Envelope->EF = ITInstrument->Envelope[Count2].Flg & 7;
                    Envelope->ENEA = ITInstrument->Envelope[Count2].Num;
                    Envelope->ELBN = ITInstrument->Envelope[Count2].LpB;
                    Envelope->ELEN = ITInstrument->Envelope[Count2].LpE;
                    Envelope->ESLBN = ITInstrument->Envelope[Count2].SLB;
                    Envelope->ESLEN = ITInstrument->Envelope[Count2].SLE;
                    Envelope->PEN = EnvelopeNode;
                    Envelope->ATA = Count2;

                    for ( Count3 = 0 ; Count3 < Instrument->PEI->Envelope[Count2].ENEA ; Count3 ++ ) {

                        EnvelopeNode[Count3].Tick = ITInstrument->Envelope[Count2].Node[Count3].Tick;
                        EnvelopeNode[Count3].Value = ITInstrument->Envelope[Count2].Node[Count3].Y;

                        if ( (Count2 == 0) || (Count2 == 1) ) {

                            // Volume or Panning

                            Envelope[Count3].Value *= 2;
                        }

                        if ( Count2 == 2 ) {

                            // Pitch

                            Envelope[Count3].Value *= 128;
                        }
                    }
                }


                // Import Reference Map Table

                SPLRow = Instrument[Count]->PRMT;

                for ( Count2 = 0 ; Count2 < 120 ; Count2++ ) {

                    Instrument[Count]->SPLArray[Count2] = SPLRow;

                    SPLRow->Repetitions = 256;

                    if ( ITInstrument->NSKTable[Count2].Sample == 0 {

                        SPLRow->SPList[0].ListSize = 0;

                    } else {

                        SPLRow->SPList[0].ListSize = 1;

                        SPLRow->SPList[0].SamplePitch[0].Pitch = ITInstrument->NSKTable[Count2].Note;
                        SPLRow->SPList[0].SamplePitch[0].Sample = ITInstrument->NSKTable[Count2].Sample - 1;

                    }

                }

                for ( Count2 = 120 ; Count2 < 128 ; Count2++ ) {

                    Instrument[Count]->SPLArray[Count2] = SPLRow;
                    SPLRow->Repetitions = 256;

                    SPLRow->SPList[0].ListSize = 0;
                }


                // Set local effect to "none"

                Instrument[Count]->PEMI->AM = 0;

            }

            MemServe_Free (
                    MemList,
                    ITPointerList
                    );

            MemServe_Free (
                    MemList,
                    ITInstrument
                    );

        }



        // ллл Import Samples ллл

        if ( SmpNum > 0 ) {

            // Load the list of samples

            ITPointerList = MemServe_Allocate (
                    MemList,
                    4 * SmpNum;
                    4,
                    TRUE
                    );

            if ( ITPointerList == NULL ) {
                CB_CloseFile ( FileHandle );
                MemServe_FlushTemp ( MemList );
                return 0;
            }

            CB_LoadFile (
                    ITPointerList,
                    0xC0 + OrdNum + ( InsNum * 4 ),
                    FileHandle,
                    4 * SmpNum
                    );


            // Allocate space for an sample

            ITSample = MemServe_Allocate (
                    MemList,
                    sizeof ( ITSample );
                    4,
                    TRUE
                    );

            if ( ITSample == NULL ) {
                CB_CloseFile ( FileHandle );
                MemServe_FlushTemp ( MemList );
                return 0;
            }


            // Calculate size required for all samples

            Sample[0] = MemServe_Allocate (
                    MemList,
                    sizeof ( sample ) * SmpNum,
                    4,
                    TRUE
                    );

            if ( Sample[0] == NULL ) {
                CB_CloseFile ( FileHandle );
                MemServe_FlushTemp ( MemList );
                return 0;
            }


            // Import each sample

            for ( Count = 0 ; Count < SmpNum ; Count++ ) {

            }



        }


        // ллл Import Tracks ллл

        // ллл Set General Effect ллл



        MemServe_Permanent ( MemList );

}
