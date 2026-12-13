

// This is the file which contains routines pertaining to loading and clearing
// S3M's in memory.



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DPLAY_s3mload
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

// this is the C routine that will load the S3M as a DAM.

uint8 * DPLAY_s3mload (
        uint8 * s3mfilename,    // Pointer to null terminated filename
        uint8 sbgusemulation,    // 0 = Emulate ST3 with an SB
                                // 1 = Emulate ST3 with a GUS
                                // 2 = Emulate "ideal" mode
        MEMSERVE_LISTHANDLE MemList     // Memory list for allocations
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        FILE * filehandle;                  // Handle for the S3M file

        void * s3mimage;
        uint32 s3msize;
        void * s3mdecoded;

        // АБВллллллллллллл CODE лллллллллллллВБА

        filehandle = fopen (
                s3mfilename,
                "rb"
                );

        fseek (
                filehandle,
                0,
                SEEK_END
                );

        s3msize = ftell ( filehandle );

        fseek (
                filehandle,
                0,
                SEEK_SET
                );

        s3mimage = MemServe_Allocate (
                MemList,
                s3msize,
                4,
                NULL
                );

        if ( s3mimage == NULL ) { return NULL; }

        fread (
                s3mimage,
                1,
                s3msize,
                filehandle
                );

        s3mdecoded = DPLAY_s3mdecode (
                s3mimage,
                sbgusemulation,
                MemList
                );

        MemServe_Free (
                MemList,
                s3mimage
                );

        fclose ( filehandle );

        return ( s3mdecoded );


}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// freedam
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void freedam (
        void * DAM,         // Pointer to DAM image to free
        MEMSERVE_LISTHANDLE MemList     // Memory list for allocations
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 * tempptr, *tempptr2; // temporary pointers to aid in the freeing
        uint32  counter; //, counter2;  // arbitrary ints for "for" loops

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( DAM == NULL ) { return; }

        tempptr = DAM;

        //deallocate "primary header"
        if ((*((void **)tempptr)) != 0 ) {
                MemServe_Free ( MemList, *((void **)tempptr) );
        }

        //deallocate "song variables"
        if ((*((void **)(tempptr+4))) != 0 ) {
                MemServe_Free ( MemList, *((void **)(tempptr+4)) );
        }

        //deallocate instrument objects
        if ((*((uint32 *)(tempptr+8))) != 0 ) {
                MemServe_Free ( MemList, *((void **)(tempptr+24)) );
        }

        //deallocate global effects objects
        if ((*((uint32 *)(tempptr+20))) != 0 ) {
                tempptr2=(void *)(((*((uint32 *)(tempptr+8))) + (*((uint32 *)(tempptr+12))) + (*((uint32 *)(tempptr+16)))) <<2);
                tempptr2=(void *)((uint32)tempptr2+(uint32)tempptr+24);
                MemServe_Free ( MemList, *((void**)tempptr2) );
        }

        //deallocate sample data
        if ((*((uint32 *)(tempptr+12))) != 0 ) {
                tempptr2=(void *)((*((uint32 *)(tempptr+8)) <<2) + (uint32)tempptr+24);
                for (counter=0;counter < *((uint32 *)(tempptr+12));counter++) {
                    if ((*((uint32 *)(tempptr2+(counter*4)))) != 0) {
                        if ( *(uint32 *)(*((uint32 *)(tempptr2+(counter*4)))+10) != 0) {
                           MemServe_Free ( MemList, *(void **)(*((uint32 *)(tempptr2+(counter*4)))+10) );
                        }
                    }
                }
        }

        //deallocate track data
        if ((*((uint32 *)(tempptr+16))) != 0 ) {
                tempptr2=(void *)((*((uint32 *)(tempptr+8)) <<2) + (*((uint32 *)(tempptr+12)) <<2) + (uint32)tempptr+24);
                for (counter=0;counter < *((uint32 *)(tempptr+16));counter++) {
                    if (*(void **)(tempptr2) != NULL) {
                        if (*(uint32 *)(*((uint32 *)(tempptr2))+11) != 0) {
                            if (*(uint8 *)(*((uint32 *)(tempptr2))+10) == 0) {
                                MemServe_Free ( MemList, *(void **)(*((uint32 *)(tempptr2))+11) );
                            }
                        }
                    }
                    tempptr2=tempptr2+4;
                }
        }

        //deallocate sample objects
        if ((*((uint32 *)(tempptr+12))) != 0 ) {
                tempptr2=(void *)((*((uint32 *)(tempptr+8))) <<2);
                tempptr2=(void *)((uint32)tempptr2+(uint32)tempptr+24);
                MemServe_Free ( MemList, *((void**)tempptr2) );
        }

        //deallocate track objects
        if ((*((uint32 *)(tempptr+16))) != 0 ) {
                tempptr2=(void *)((*((uint32 *)(tempptr+8)) + *((uint32 *)(tempptr+12))) <<2);
                tempptr2=(void *)((uint32)tempptr2+(uint32)tempptr+24);
                MemServe_Free ( MemList, *((void**)tempptr2) );
        }

        MemServe_Free ( MemList, DAM );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// freeslot
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

extern void * slot[];

void freeslot (
        uint32 slotno,                   // Slot number to free
        MEMSERVE_LISTHANDLE MemList     // Memory list for allocations
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        // АБВллллллллллллл CODE лллллллллллллВБА

        if (slot[slotno] != NULL)  {

                freedam (
                        (void *) slot[slotno],
                        MemList
                        );

                slot[slotno]=0;

        }

}





// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DPLAY_s3mdecode
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

// This decodes a previously loaded image of an S3M into a DAM.

uint8 * DPLAY_s3mdecode (
        uint8 * s3mimage,        // Pointer to loaded S3M image
        uint8 sbgusemulation,    // 0 = Emulate ST3 with an SB
                                // 1 = Emulate ST3 with a GUS
                                // 2 = Emulate "ideal" mode
        MEMSERVE_LISTHANDLE MemList     // Memory list for allocations
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        /* Pointers */
        uint8 * loadbufferptr;  /* for loading sections of the s3m at a time */
        uint8 * loadbufferptr2; /* for loading sections of the s3m at a time */
        uint16 * listbufferptr;  /* for loading pointer lists */
        uint8 * mainpointersptr;   /* "main pointers" section of DAM */

        // "primary header" section of DAM
        struct primaryheader * primaryheaderptr;

        // "song variables" section of DAM
        struct songvariables * songvariablesptr;

        // "sample" object of DAM
        struct sample * sampleptr;

        // "track" object of DAM
        struct track * trackptr;

        // "global effect" object of DAM
        struct globaleffect * globaleffectptr;

        // "effect module" object of DAM
        struct effectmodule * effectmoduleptr;

        /* the following pointers are for quickly referencing parts of
           the "main pointers" section. */

        uint8 ** instlistptr;    /* pointer to list of instrument pointers */
        uint8 ** samplistptr;    /* pointer to list of sample pointers */
        uint8 ** tracklistptr;   /* pointer to list of track pointers */
        uint8 ** globefflistptr; /* pointer to list of global effects pointers */
        uint8 ** globeffdefptr;  /* pointer to ptr to global effect defaults */

        uint8 * tempptr,*tempptr2,*tempptr3; /* temporary pointers to aid in the loading */
        signed long int index, index2, index3;  /* temporary indices */
        uint8 * remaptable;      /* temporary pattern remapping table */
        uint8 * rowdata;         /* 160 byte row data for current pattern row */
        uint8 * remapdata;       /* 160 byte "stack" table for remapping */
        uint32 remapsize;        /* size of the remapping */


        /* These are the info from the S3M header */
        uint16 s3mordnum,s3msmpnum,s3mpatnum,s3mflags,s3mctwv,s3mffi;
        uint8 s3mgv,s3mis,s3mit,s3mmv,s3muc,s3mdp;


        uint32 counter,counter2; /* arbitrary ints for "for" loops */
        uint32 ColumnCounter;    /* counter for pattern decoder */

                /* command memory mapping data */
        static uint16 s3mcmdmap1[]={7,36,37,38,42,49,50,51,1,39,2,40,53,
                24,33,34,35,36,37,38,39,41,42,43,44,45,
                46,47,48,49,50,51,52,54,55,56,57,58,1,39,2,40,53};

        static uint16 s3mcmdmap2[]={8,36,37,38,41,42,49,50,51,1,39,2,40,53,1,47,
                24,33,34,35,36,37,38,39,41,42,43,44,45,
                46,47,48,49,50,51,52,54,55,56,57,58,1,39,2,40,53,1,47};

        static uint16 s3mcmdmap3[]={1,36,3,37,38,39,2,40,53,1,41,1,42,1,46,
                1,47,1,48,1,49,1,50,1,51,1,52,1,55,1,57,1,36,3,37,38,39,2,
                40,53,1,41,1,42,1,46,1,47,1,48,1,49,1,50,1,51,1,52,1,55,1,57};

        uint16 * ChosenCMDMap;    // Pointer to the correct map
        uint32 SizeOfCMDMap;     // Size of the CMD Map in bytes
        uint8 CMDMapSlots;       // Amount of slots assumed by the CMD map

                /* These are for loading the patterns */
        uint32 tracklen[32];             /* lengths of the 32 tracks */
        uint8 * trackwri[32];            /* pointers to write to */
        uint8 trackpos[32];              /* current row of decoding */
        uint8 infobyte;                  /* current infobyte from S3M */
        uint8 CurrReadRow;               /* current reading row from S3M */
        uint32 LengthAdd;                /* for adding up track lengths */
        uint32 ChannelAmount;            /* 31 or 32 channels? */

        uint32 FilePRSD;

        // АБВллллллллллллл CODE лллллллллллллВБА


  /* This part of the code will load up the main header, get the
     needed values, and discard it. */

        loadbufferptr = s3mimage;

        s3mordnum= LEND_UINT16 (*((unsigned short int *) (loadbufferptr+0x20)));
        s3msmpnum=LEND_UINT16 (*((unsigned short int *) (loadbufferptr+0x22)));
        s3mpatnum=LEND_UINT16 (*((unsigned short int *) (loadbufferptr+0x24)));
        s3mflags=LEND_UINT16 (*((unsigned short int *) (loadbufferptr+0x26)));
        s3mctwv=LEND_UINT16 (*((unsigned short int *) (loadbufferptr+0x28)));
        s3mffi=LEND_UINT16 (*((unsigned short int *) (loadbufferptr+0x2A)));

        s3mgv=* ((uint8 *) (loadbufferptr+0x30));
        s3mis=* ((uint8 *) (loadbufferptr+0x31));
        s3mit=* ((uint8 *) (loadbufferptr+0x32));
        s3mmv=* ((uint8 *) (loadbufferptr+0x33));
        s3muc=* ((uint8 *) (loadbufferptr+0x34));
        s3mdp=* ((uint8 *) (loadbufferptr+0x35));

  /* Hurray.  Now that we have the S3M's dimensions, we can make our
     DAM "main pointers" section. */

        // "Main Pointers" size=24 + insts*4 + samps*4 + pats*128 + globeff*4 + 4

        mainpointersptr = (uint8 *)MemServe_Allocate (
                MemList,
                24 + (s3msmpnum<<2) + (s3mpatnum<<7) + 4 + 4,
                4,
                MEMSERVE_TEMP
                );

        if (mainpointersptr == NULL)   {
                MemServe_FlushTemp( MemList );
                return(NULL);
        }

        // Now set up the easy-reference pointers.

        instlistptr = (void *)(mainpointersptr + 24);
        samplistptr = (void *)(mainpointersptr + 24);
        tracklistptr = (void *)(mainpointersptr + 24 + (s3msmpnum<<2));
        globefflistptr = (void *)(mainpointersptr + 24 + (s3msmpnum<<2) + (s3mpatnum<<7));
        globeffdefptr = (void *)(mainpointersptr + 24 + (s3msmpnum<<2) + (s3mpatnum<<7) + 4);

        *globeffdefptr = NULL;    //No global effects definitions (defaults)

        // Now set whatever else in "Main Pointers" that we can for now.

        *((unsigned long int *)(mainpointersptr+8))= 0;
        *((unsigned long int *)(mainpointersptr+12))= s3msmpnum;
        *((unsigned long int *)(mainpointersptr+16))= s3mpatnum<<5;
        *((unsigned long int *)(mainpointersptr+20))= 1;

  /* Victory!  OK, now we'll initialize the next part of the S3M which is
     the "primary header". */

        *((uint8 **)mainpointersptr)=(uint8 *) MemServe_Allocate (
                MemList,
                sizeof (struct primaryheader),
                4,
                MEMSERVE_TEMP
                );

        if ((* ((uint8 **)mainpointersptr)) == NULL)   {
                MemServe_FlushTemp ( MemList );
                return(NULL);
        }

        primaryheaderptr=*((void **)mainpointersptr);

        /* Now fill the primary header with the appropriate stuff */

        /* copy song title */
        memcpy(&primaryheaderptr->SNAME,loadbufferptr,28);

  /* That was easy.  OK, next we'll initialize the "song variables". */

        if (s3mctwv < 0x1310) {
                ChosenCMDMap = s3mcmdmap1;
                SizeOfCMDMap = 43*2;
                CMDMapSlots = 3;
        }
        else {
                if (s3mctwv >= 0x1400) {
                        ChosenCMDMap = s3mcmdmap3;
                        SizeOfCMDMap = 62*2;
                        CMDMapSlots = 14;
                }
                else {
                        ChosenCMDMap = s3mcmdmap2;
                        SizeOfCMDMap = 48*2;
                        CMDMapSlots = 4;
                }
        }

        /* "song variables" size= sizeof(struct songvariables) + 32*3 + 2*s3mordnum + SizeOfCMDMap + 1 */

        tempptr=(uint8 *)MemServe_Allocate (
                MemList,
                sizeof(struct songvariables)+SizeOfCMDMap+1+32*3+(s3mordnum<<1),
                4,
                MEMSERVE_TEMP
                );

        if (tempptr == NULL)   {
                MemServe_FlushTemp ( MemList );
                return (NULL);
        }

        songvariablesptr=(void*)tempptr;

        * ((uint8 **)(mainpointersptr+4))=tempptr;

        /* Now fill it with the appropriate info */

        songvariablesptr->IMV = s3mmv&127;
        songvariablesptr->IS = s3mis*6;
        songvariablesptr->IGV = 0x80;
        songvariablesptr->IVF = s3mgv*2;


        /* bpm = 600000000 / mspb */
        /* mspb = 600000000 / bmp */

        songvariablesptr->IT = 600000000/s3mit;
        songvariablesptr->IPS = 128;
        songvariablesptr->RO = 0;
        songvariablesptr->F1 = ((~s3mflags)&1)+((s3mflags&8)<<1);

        if (s3mctwv < 0x1400) {
           if (sbgusemulation==0) {
              songvariablesptr->F2 = 1+2+(((~s3mflags)&64)>>3)+16;
              songvariablesptr->F3 = 4+8+((s3mmv&128)>>7);
           }
           if (sbgusemulation==1) {
              songvariablesptr->F2 = 1+2+(((~s3mflags)&64)>>3)+16;
              songvariablesptr->F3 = 4+((s3mmv&128)>>7);
           }
           if (sbgusemulation==2) {
              songvariablesptr->F2 = 1+2+(((~s3mflags)&64)>>3)+16;
              songvariablesptr->F3 = 4+8+((s3mmv&128)>>7);
           }
        }
        else {
           songvariablesptr->F2 = 1+(((~s3mflags)&64)>>3)+16;
           songvariablesptr->F3 = 4+16+((s3mmv&128)>>7);
        }

        if (sbgusemulation==0) {
           songvariablesptr->F4 = 2;
        }
        if (sbgusemulation==1) {
           songvariablesptr->F4 = 1;
        }
        if (sbgusemulation==2) {
           songvariablesptr->F4 = 1;
        }

        songvariablesptr->F5 = 0;
        songvariablesptr->SOL = s3mordnum;
        songvariablesptr->AT = 31;
        memset(&songvariablesptr->IMP,255,16);
        memset(&songvariablesptr->IMB,0,32);
        songvariablesptr->PITV = (void *)(((uint8 *)songvariablesptr) + sizeof(struct songvariables));
        songvariablesptr->PITP = (void *)(((uint8 *)songvariablesptr) + sizeof(struct songvariables) + 32);
        songvariablesptr->PTS = (void *)(((uint8 *)songvariablesptr) + sizeof(struct songvariables) + 64);
        songvariablesptr->POL = (void *)(((uint8 *)songvariablesptr) + sizeof(struct songvariables) + 96);
        songvariablesptr->PCMM = (void *)(((uint8 *)songvariablesptr) + sizeof(struct songvariables) + 96 + (s3mordnum<<1));

        // Set pitch limit information

        if ((s3mflags&16) == 16) {
           songvariablesptr->F1 = songvariablesptr->F1 + 64;
           songvariablesptr->LPLM = 4173*256;
           songvariablesptr->UPLM = 31596*256;
        }
        else {
           if (s3mctwv >= 0x1400) {
                songvariablesptr->F1 = songvariablesptr->F1+32;
                songvariablesptr->LPLM = 0;
                songvariablesptr->UPLM = -1;
           }
           else {
                if (sbgusemulation==0) {
                   songvariablesptr->LPLM = 435*256;
                   songvariablesptr->UPLM = 223695*256;
                }
                else {
                   songvariablesptr->LPLM = 433*256;
                   songvariablesptr->UPLM = 223702*256;
                }
           }
        }

        // Set version emulation information

        if (s3mctwv < 0x1310) {
                songvariablesptr->F3 = songvariablesptr->F3+32;
//                say ("Initiating Scream Tracker v3.01b emulation.");
        }
        else {
                if (s3mctwv >= 0x1400) {
                        songvariablesptr->F3 = songvariablesptr->F3+32+64;
//                        say ("Initiating Impulse Tracker emulation.");
                }
                else {
                        songvariablesptr->F3 = songvariablesptr->F3+64;
//                        say ("Initiating Scream Tracker v3.2/3.21 emulation.");
                }

        }

        /* Initial Track Volumes are all 128 */
        memset(songvariablesptr->PITV,128,32);


        /* Load the "channel settings" from the S3M */

        loadbufferptr = s3mimage + 0x40;

        /* Set default track settings */

        if (s3mctwv < 0x1400) {
                // WHAT TO DO FOR SCREAM TRACKER!!!!!!!!!
            ChannelAmount=31;

            /* Set "track settings" based on S3M channel settings */
            for (counter=0;counter < 8;counter++) {
                    songvariablesptr->PTS[counter]=16;
                    if (sbgusemulation==0) {
                       songvariablesptr->PITP[counter]=0;
                    }
                    else {
                       songvariablesptr->PITP[counter]=3*8;
                    }
            }
            for (counter=8;counter < 16;counter++) {
                    songvariablesptr->PTS[counter]=16;
                    if (sbgusemulation==0) {
                       songvariablesptr->PITP[counter]=128;
                    }
                    else {
                       songvariablesptr->PITP[counter]=12*8;
                    }
            }
            for (counter=16;counter < 32;counter++) {
                    songvariablesptr->PTS[counter]=16;
                    songvariablesptr->PITP[counter]=8*8;
            }

            // Allocate the 1k precalculation table
            remaptable = (uint8 *)MemServe_Allocate (
                MemList,
                1024,
                4,
                MEMSERVE_TEMP
                );

            if (remaptable == NULL)   {
                MemServe_FlushTemp ( MemList );
                return ( NULL );
            }

            memset (remaptable,0,1024);

            for (counter=0;counter < 32;counter++) {
                    tempptr2=(VOID *)(counter*32);
                    for (counter2=0;counter2<32;counter2++) {
                            if ((((loadbufferptr[counter2])&31) == (uint8)counter) && (((loadbufferptr[counter2])&128) == 0)) {
                                    remaptable[(uint32)(tempptr2)]=(uint8)counter2+1;
                                    tempptr2++;
                            }
                    }
                    if ((uint32)tempptr2 > (counter*32)) {
                            remaptable[(uint32)(tempptr2)-1]=remaptable[(uint32)(tempptr2)-1]+128;
                    }
            }
        }
        else {
                // WHAT TO DO FOR IMPULSE TRACKER!!!!!!!!!
            ChannelAmount=32;

            /* Set "track settings" based on S3M channel settings */
            for (counter=0;counter < 32;counter++) {
                    if ((loadbufferptr[counter]&128)==0) {
                       songvariablesptr->PTS[counter]=16;
                    }
                    else {
                       songvariablesptr->PTS[counter]=16+32;
                    }
                    songvariablesptr->PITP[counter]=8*8;
            }

            for (counter=0;counter < 32;counter++) {
                    loadbufferptr[counter]=(loadbufferptr[counter]&224) + counter;
            }

            remaptable = (uint8 *)MemServe_Allocate (
                MemList,
                1024,
                4,
                MEMSERVE_TEMP
                );
            if (remaptable == NULL)   {
                MemServe_FlushTemp ( MemList );
                return(NULL);
            }

            memset (remaptable,0,1024);

            for (counter=0;counter < 32;counter++) {
                    remaptable[counter*32]=counter+1+128;
            }

        }

        if (s3mctwv == 0x1300) { songvariablesptr->F2 = songvariablesptr->F2 & 247;}

        /* Load the "default pan settings" if they're there */
        if (s3mctwv > 0x131F) {

                loadbufferptr2 = s3mimage + (0x60+s3mordnum+(s3mpatnum*2)+(s3msmpnum*2));

                for (counter=0;counter < 32;counter++) {
                        if (((loadbufferptr2[counter])&32) == 32)
                                {*((songvariablesptr->PITP)+(loadbufferptr[counter]&31)) = (loadbufferptr2[counter]&15)*8;}
                }

                loadbufferptr2 = NULL;
        }


        /* Load up the orders */

        loadbufferptr = s3mimage + 0x60;

        for (counter=0;counter < s3mordnum;counter++) {
                if (loadbufferptr[counter] < 254) {songvariablesptr->POL[counter]=loadbufferptr[counter];}
                if (loadbufferptr[counter] == 254) {songvariablesptr->POL[counter]=65534;}
                if (loadbufferptr[counter] == 255) {songvariablesptr->POL[counter]=65535;}
        }


        /* Now write the S3M command memory mapping data */

        songvariablesptr->PCMM[0] = CMDMapSlots;  /* there are 4 memory blocks */
        memcpy((songvariablesptr->PCMM)+1,ChosenCMDMap,SizeOfCMDMap);


  /* Finally!  Sheesh!  OK now let's load up the samples, one by one. */

        /* First, allocate a block for the samples */

        tempptr=(uint8 *)MemServe_Allocate (
                MemList,
                s3msmpnum*sizeof(struct sample),
                4,
                MEMSERVE_TEMP
                );
        if (tempptr == NULL)   {
                MemServe_FlushTemp ( MemList );
                return (NULL);
        };

        memset (tempptr,0,s3msmpnum* sizeof(struct sample));

        /* And assign parts of that block to each sample */
        for (counter=0;counter < s3msmpnum;counter++) {
                samplistptr[counter]=tempptr+(counter*sizeof (struct sample));
        }

        /* Next, load up listbufferptr with all the "parapointers" to
           the samples for easy reference when loading */

        listbufferptr = (void *) (s3mimage + 0x60+s3mordnum);

        /* Now, load one S3M sample header at a time and shove it into the
           DAM sample header.  Also allocate real sample memory and load
           up tha sample! */
        for (counter=0;counter < s3msmpnum;counter++) {

                sampleptr=(void *)samplistptr[counter];

                /* load 50h bytes from parapointer*16 to loadbufferptr */

                loadbufferptr = s3mimage + ( (uint32)(LEND_UINT16 (listbufferptr[counter])) )*16;

                /* copy dos filename and sample name */
                memcpy(&sampleptr->FNAME,loadbufferptr+1,12);
                memcpy(&sampleptr->SNAME,loadbufferptr+30,28);

                if ((loadbufferptr[0])==1) {

                        sampleptr->SN=counter;
                        /* load and convert a sample */
                        sampleptr->LS=LEND_UINT32 (*((unsigned long int *)(loadbufferptr+0x10)));
                        sampleptr->LBGN=LEND_UINT32 (*((unsigned long int *)(loadbufferptr+0x14)));
                        sampleptr->LEND=LEND_UINT32 (*((unsigned long int *)(loadbufferptr+0x18)));
                        sampleptr->PHZ=LEND_UINT32 (*((unsigned long int *)(loadbufferptr+0x20)));//)*110218)>>16;
                        sampleptr->DV=loadbufferptr[0x1c]<<1;
                        //sampleptr->SDF=((loadbufferptr[0x1f]&1)<<2) + ((loadbufferptr[0x1f]&4)>>2) + 128;
                        sampleptr->SDF=((loadbufferptr[0x1f]&1)<<2) + 128;
                        sampleptr->DPP=255;
                        sampleptr->GV=128;

                        /* allocate length bytes for the sample */

                        if (sampleptr->LS > 0) {
                           if (((loadbufferptr[0x1f])&4)==4) {sampleptr->LS = sampleptr->LS*2;}

                           sampleptr->PRSD=(void*)MemServe_Allocate (
                                MemList,
                                sampleptr->LS,
                                4,
                                MEMSERVE_TEMP
                                );
                           if (sampleptr->PRSD == NULL)  {
                                MemServe_FlushTemp ( MemList );
                                return (NULL);
                           }

                           /* load in the sample */

                           FilePRSD = loadbufferptr[0x0D];
                           FilePRSD <<= 16;
                           FilePRSD += LEND_UINT16 (*(uint16 *)(loadbufferptr+0x0E));
                           FilePRSD <<= 4;

                           memcpy (
                                    sampleptr->PRSD,
                                    s3mimage + FilePRSD,
                                    sampleptr->LS
                                    );

                           /* TEMPORARY change 16 bit sample to 8 bit */
                           tempptr2=sampleptr->PRSD;
                           if (((loadbufferptr[0x1f])&4)==4){
                               sampleptr->LS=sampleptr->LS/2;
                               for (counter2=0;counter2 < sampleptr->LS;counter2++) {
                                    tempptr2[counter2]=tempptr2[(counter2*2)+1];
                               }
                           }

                           /* change unsigned sample to signed */
                           tempptr2=sampleptr->PRSD;
                           if (s3mffi==2){
                               for (counter2=0;counter2 < sampleptr->LS;counter2++) {
                                    tempptr2[counter2]=tempptr2[counter2]+128;
                               }
                           }

                        }
                        else
                        {
                           sampleptr->PRSD=0;

                        }
                }
                else   {
                        /* set a generic unused sample */
                        sampleptr->SN=-1;
                        sampleptr->DV=128;
                        sampleptr->PHZ=8363;
                        sampleptr->DPP=255;
                        sampleptr->GV=128;
                }
        }

        listbufferptr = NULL;
        loadbufferptr = NULL;

  /* Okay, now all the samples are loaded.  Now for the hardest part of all,
     loading/decoding the patterns and then encoding them again. */

        /* Load a list of parapointers to the patterns */

        listbufferptr = (void *) (s3mimage + 0x60+s3mordnum+(s3msmpnum*2));

        /* now allocate 19*32*s3mpatnum bytes for track headers */
        tempptr=(void*)MemServe_Allocate (
                MemList,
                19*32*s3mpatnum,
                4,
                MEMSERVE_TEMP
                );
        if (tempptr == NULL)   {
                MemServe_FlushTemp ( MemList );
                return (NULL);
        }

        memset(tempptr,0,19*32*s3mpatnum);

        for (counter=0;counter < s3mpatnum*32;counter++) {

                /* assign tempptr to a track header */
                tracklistptr[counter]=tempptr+(counter*19);
        }

        rowdata = (uint8 *)MemServe_Allocate (
                MemList,
                32*5,
                4,
                MEMSERVE_TEMP
                );
        if (rowdata == NULL)   {
                MemServe_FlushTemp ( MemList );
                return(NULL);
        }

        remapdata = (uint8 *)MemServe_Allocate (
                MemList,
                32*5,
                4,
                MEMSERVE_TEMP
                );

        if (remapdata == NULL)   {
                MemServe_FlushTemp ( MemList );
                return(NULL);
        }

        for (counter=0;counter < s3mpatnum;counter++) {

                // load up the packed pattern data into loadbufferptr

                *((unsigned short int *)tempptr) = *((unsigned short int *)(s3mimage + (( (uint32)(LEND_UINT16 (listbufferptr[counter])) )*16)));

                *((unsigned short int *)tempptr)=LEND_UINT16 (*((unsigned short int *)tempptr));

                loadbufferptr = s3mimage + (( (uint32)(LEND_UINT16 (listbufferptr[counter])) )*16) + 2;

                tempptr = NULL;

                // Now precalculate the size of the 32 decoded tracks based
                // on the s3m pattern (put sizes in tracks[x])

                tempptr=loadbufferptr;

                memset (&tracklen,0,32*4);
                memset (&trackpos,0,32);

                for (CurrReadRow=0; CurrReadRow < 64; CurrReadRow++) {

                   // Decode the current row into rowdata
                   for (counter2=0; counter2 < 32*5; counter2=counter2+5) {
                      *((uint32*)(rowdata+counter2))= LEND_UINT32 ( 0xFFFF00FF );
                      rowdata[(counter2)+4]=0;
                   }

                   for (;;) {

                      infobyte=*tempptr;
                      ++tempptr;

                      if (infobyte==0) { break; }

                      index2=((infobyte&31)*5);

                      if ((infobyte&32)==32) {
                        rowdata[index2]=*tempptr;
                        ++tempptr;
                        rowdata[index2+1]=*tempptr;
                        ++tempptr;
                      }
                      index2=index2+2;

                      if ((infobyte&64)==64) {
                        rowdata[index2]=*tempptr;
                        ++tempptr;
                      }
                      ++index2;

                      if ((infobyte&128)==128) {
                        rowdata[index2]=*tempptr;
                        ++tempptr;
                        rowdata[index2+1]=*tempptr;
                        ++tempptr;
                      }
                      index2=index2+2;

                   }

                   for (ColumnCounter=0 ; ColumnCounter < ChannelAmount ; ColumnCounter++) {

                     // Set remapdata according to the channels that we will
                     // try to shove into this track

                     for (counter2=0; counter2 < 32*5; counter2=counter2+5) {
                      *((uint32*)(remapdata+counter2))= LEND_UINT32 ( 0xFFFF00FF );
                        remapdata[(counter2)+4]=0;
                     }

                     index2=ColumnCounter*32;  //this is our index in remaptable
                     index=0;  //this is our index in remapdata
                     for (;;) {
                        if (remaptable[index2]==0) {
                           remapsize=index;
                           break;
                        }

                        //remap col # ((remaptable[index2])&127)-1 to
                        //   remapdata[index*5]
                        index3 = (((remaptable[index2])&127)-1)*5;
                        *((uint32*)(remapdata+index))=*((uint32*)(rowdata+index3));
                        remapdata[index+4]=rowdata[index3+4];
                        index=index+5;

                        if (((remaptable[index2])&128)==128) {
                           remapsize=index;
                           break;
                        }
                        ++index2;
                     }

                     // Check from right to left for a rowcol with a sample
                     // or a note.  If one is found, then search all rowcols to
                     // the left of that one (if any) and erase the note / samp
                     // fields where command SDx is found.

                     if (remapsize > 0) {

                        index=0;
                        for (index2=remapsize;index2 >= 0;index2=index2-5) {
                           if (index > 0) {
                                   remapdata[index2]=255;
                                   remapdata[index2+1]=0;
                           }

                           if ((remapdata[index2+3] == 19) && (((remapdata[index2+4])&(15*16))==13*16)) {
                                   index=1;
                           }
                        }

                        counter2=tracklen[ColumnCounter];

                        // Go from right to left and look for the first command.
                        // If found, and if it's S, put the S pre-command into
                        // the event list.  Otherwise do nothing.

                        for (index2=remapsize;index2 >= 0;index2=index2-5) {

                           if (remapdata[index2+3]==19) {
                              counter2=counter2+5;
                              if (remapdata[index2+4]>0) {counter2=counter2+1;}
                              break;
                           }

                        }

                        // Go through from left to right and include all note,
                        // instrument and volume events EXCEPT on columns with
                        // the G or L command.

                        for (index3=0; index3 <= remapsize; index3=index3+5) {
                           if ((remapdata[index3+3] != 7) && (remapdata[index3+3] != 12)) {

                              if ((remapdata[index3] != 255) || (remapdata[index3+1] != 0)) {
                                  if ((remapdata[index3])<254) {
                                      // Note ON, include all possible data
                                      counter2=counter2+5;
                                      if ((remapdata[index3+1])>0) {
                                          counter2=counter2+1;
                                          if (remapdata[index3+2] < 255) {counter2=counter2+1;}
                                      }
                                      else {
                                          if (remapdata[index3+2] < 255) {counter2=counter2+6;}
                                      }
                                  }
                                  if (remapdata[index3]==254) {
                                      // Note OFF, include all possible data
                                      counter2=counter2+5;
                                      if (remapdata[index3+1]>0) {
                                          counter2=counter2+6;
                                      }
                                      if (remapdata[index3+2] < 255) {counter2=counter2+6;}
                                  }
                                  if (remapdata[index3]==255) {
                                      // No note info, include all possible data
                                      if (remapdata[index3+1]>0) {
                                          counter2=counter2+6;
                                      }
                                      if (remapdata[index3+2] < 255) {counter2=counter2+6;}
                                  }
                              }
                              else {
                                  if (remapdata[index3+2] < 255) {counter2=counter2+6;}
                              }

                           }
                        }

                        // Go through from RIGHT to LEFT and look for any command
                        // for which the last word isn't 255*256.  If the command
                        // is G or L, do the special code for those two commands.
                        // If anything else, just kinda shove it in.

                        for (index3=remapsize; index3 >= 0; index3=index3-5) {

                         if ((remapdata[index3+3]==7) || (remapdata[index3+3]==12)) {
                             // This is the G and L command...

                             counter2=counter2+5;

                             if (remapdata[index3+1]>0){
                                counter2=counter2+4;
                             }
                             else {
                                if (remapdata[index3]<254) {
                                      counter2=counter2+2;
                                }
                                else
                                {
                                      if (remapdata[index3+4] > 0) {counter2=counter2+1;};
                                }
                             }

                             if (remapdata[index3]==254) {
                                 counter2=counter2+5;
                             }

                             if (remapdata[index3+2] < 255) {counter2=counter2+6;}
                             break;

                         }

                         if ((remapdata[index3+3]<255) || (remapdata[index3+4]>0)) {
                             counter2=counter2+5;
                             if (remapdata[index3+4] > 0) {++counter2;}
                             break;
                         }

                        }

                        tracklen[ColumnCounter]=counter2;
                     }
                   }

                }

                // Now initialize the 32 track headers, allocate space for
                // track data, and set tracks[x] to point to begin of tracks

                LengthAdd=0;
                for (counter2=0;counter2<ChannelAmount;counter2++) {
                        LengthAdd=LengthAdd+tracklen[(counter2)];
                }

                if (LengthAdd>0) {
                        tempptr2=(void *)MemServe_Allocate (
                                MemList,
                                LengthAdd,
                                4,
                                MEMSERVE_TEMP
                                );

                        if (tempptr2==NULL) {
                                MemServe_FlushTemp ( MemList );
                                return (NULL);
                        }
                }
                else
                        {tempptr2=NULL;}

                for (counter2=0;counter2<ChannelAmount;counter2++) {
                        trackptr=(void *)tracklistptr[counter*32+counter2];
                        trackptr->APN=counter;
                        trackptr->TNP=counter2;
                        trackptr->PTED=tempptr2;
                        tempptr2=tempptr2+tracklen[(counter2)];
                        trackptr->STED=tracklen[(counter2)];
                        trackwri[(counter2)]=trackptr->PTED;
                }
                if (ChannelAmount==31) {
                        // Set last track to something
                        trackptr=(void *)tracklistptr[counter*32+31];
                        trackptr->APN=counter;
                        trackptr->TNP=31;
                        trackptr->PTED=0;
                        trackptr->STED=0;
                }

                // Now decode the s3m and store events into tracks

                tempptr=loadbufferptr;

                memset (&trackpos,0,ChannelAmount);
                for (CurrReadRow=0; CurrReadRow < 64; CurrReadRow++) {

                   // Decode the current row into rowdata
                   for (counter2=0; counter2 < 32*5; counter2=counter2+5) {
                      rowdata[(counter2)]=255;
                      rowdata[(counter2)+1]=0;
                      rowdata[(counter2)+2]=255;
                      rowdata[(counter2)+3]=255;
                      rowdata[(counter2)+4]=0;
                   }

                   for (;;) {

                      infobyte=*tempptr;
                      ++tempptr;

                      if (infobyte==0) { break; }

                      index2=((infobyte&31)*5);

                      if ((infobyte&32)==32) {
                        rowdata[index2]=*tempptr;
                        ++tempptr;
                        rowdata[index2+1]=*tempptr;
                        ++tempptr;
                      }
                      index2=index2+2;

                      if ((infobyte&64)==64) {
                        rowdata[index2]=*tempptr;
                        ++tempptr;
                      }
                      ++index2;

                      if ((infobyte&128)==128) {
                        rowdata[index2]=*tempptr;
                        ++tempptr;
                        rowdata[index2+1]=*tempptr;
                        ++tempptr;
                      }
                      index2=index2+2;

                   }

                   for (ColumnCounter=0 ; ColumnCounter < ChannelAmount ; ColumnCounter++) {

                     // Set remapdata according to the channels that we will
                     // try to shove into this track

                     for (counter2=0; counter2 < 32*5; counter2=counter2+5) {
                        remapdata[(counter2)]=255;
                        remapdata[(counter2)+1]=0;
                        remapdata[(counter2)+2]=255;
                        remapdata[(counter2)+3]=255;
                        remapdata[(counter2)+4]=0;
                     }

                     index2=ColumnCounter*32;  //this is our index in remaptable
                     index=0;  //this is our index in remapdata
                     for (;;) {
                        if (remaptable[index2]==0) {
                           remapsize=index;
                           break;
                        }

                        //remap col # ((remaptable[index2])&127)-1 to
                        //   remapdata[index*5]
                        index3 = (((remaptable[index2])&127)-1)*5;
                        *((uint32*)(remapdata+index))=*((uint32*)(rowdata+index3));
                        remapdata[index+4]=rowdata[index3+4];
                        index=index+5;

                        if (((remaptable[index2])&128)==128) {
                           remapsize=index;
                           break;
                        }
                        ++index2;
                     }

                     // Check from right to left for a rowcol with a sample
                     // or a note.  If one is found, then search all rowcols to
                     // the left of that one (if any) and erase the note / samp
                     // fields where command SDx is found.

                     if (remapsize > 0) {

                        index=0;
                        for (index2=remapsize;index2 >= 0;index2=index2-5) {
                           if (index > 0) {
                                   remapdata[index2]=255;
                                   remapdata[index2+1]=0;
                           }

                           if ((remapdata[index2+3] == 19) && (((remapdata[index2+4])&(15*16))==13*16)) {
                                   index=1;
                           }
                        }

                        tempptr3=trackwri[ColumnCounter];

                        // Go from right to left and look for the first command.
                        // If found, and if it's S, put the S pre-command into
                        // the event list.  Otherwise do nothing.

                        for (index2=remapsize;index2 >= 0;index2=index2-5) {

                           if (remapdata[index2+3]==19) {
                              tempptr3[0]=CurrReadRow-trackpos[ColumnCounter];
                              trackpos[ColumnCounter]=CurrReadRow;
                              tempptr3[1]=0x7d;
                              tempptr3[2]=59;
                              tempptr3[3]=0;
                              tempptr3[4]=1;
                              if (remapdata[index2+4] > 0) {
                                  tempptr3[5]=remapdata[index2+4];
                                  tempptr3[2]=tempptr3[2]+128;
                                  tempptr3=tempptr3+1;
                              }
                              tempptr3=tempptr3+5;
                              break;
                           }

                        }

                        // Go through from left to right and include all note,
                        // instrument and volume events EXCEPT on columns with
                        // the G or L command.

                        for (index2=0; index2 <= remapsize; index2=index2+5) {
                           if ((remapdata[index2+3] != 7) && (remapdata[index2+3] != 12)) {

                               if ((remapdata[index2] != 255) || (remapdata[index2+1] != 0)) {
                                   if (remapdata[index2] < 254) {
                                       // Note ON, include all possible data
                                       tempptr3[0]=CurrReadRow-trackpos[ColumnCounter];
                                       trackpos[ColumnCounter]=CurrReadRow;
                                       tempptr3[1]=0x7c;
                                       tempptr3[2]=0;
                                       tempptr3[3]=(remapdata[index2]&15)+((remapdata[index2]>>4)*12)+12;
                                       tempptr3[4]=0;
                                       tempptr3=tempptr3+5;
                                       if (remapdata[index2+1] > 0) {
                                           // Note and instrument data specified
                                           tempptr3 -= 3;
                                           tempptr3[0]=tempptr3[0]+128;
                                           tempptr3[3]=remapdata[index2+1]-1;
                                           if (remapdata[index2+2] < 255) {
                                               tempptr3[0]=tempptr3[0]&127;
                                               tempptr3[1]=tempptr3[1]+128;
                                               tempptr3[4]=remapdata[index2+2]*2;
                                               tempptr3=tempptr3+1;
                                           }
                                           tempptr3 += 4;
                                       }
                                       else {
                                           if (remapdata[index2+2] < 255) {
                                           tempptr3[0]=CurrReadRow-trackpos[ColumnCounter];
                                           trackpos[ColumnCounter]=CurrReadRow;
                                           tempptr3[1]=0x7d;
                                           tempptr3[2]=4+128;
                                           tempptr3[3]=0;
                                           tempptr3[4]=0;
                                           tempptr3[5]=remapdata[index2+2]*2;
                                           tempptr3=tempptr3+6;
                                           }
                                       }
                                   }
                                   if (remapdata[index2]==254) {
                                       // Note OFF, include all possible data

                                       tempptr3[0]=CurrReadRow-trackpos[ColumnCounter];
                                       trackpos[ColumnCounter]=CurrReadRow;
                                       tempptr3[1]=0x7d;
                                       tempptr3[2]=2;
                                       tempptr3[3]=0;
                                       tempptr3[4]=0;
                                       tempptr3=tempptr3+5;
                                       if (remapdata[index2+1] > 0) {
                                           tempptr3[0]=CurrReadRow-trackpos[ColumnCounter];
                                           trackpos[ColumnCounter]=CurrReadRow;
                                           tempptr3[1]=0x7d;
                                           tempptr3[2]=6+128;
                                           tempptr3[3]=0;
                                           tempptr3[4]=0;
                                           tempptr3[5]=remapdata[index2+1]-1;
                                           tempptr3=tempptr3+6;
                                       }
                                       if (remapdata[index2+2] < 255) {
                                           tempptr3[0]=0;
                                           tempptr3[1]=0x7d;
                                           tempptr3[2]=4+128;
                                           tempptr3[3]=0;
                                           tempptr3[4]=0;
                                           tempptr3[5]=remapdata[index2+2]*2;
                                           tempptr3=tempptr3+6;

                                       }
                                   }
                                   if (remapdata[index2]==255) {
                                       // No note info, include all possible data
                                       if (remapdata[index2+1] > 0) {
                                           tempptr3[0]=CurrReadRow-trackpos[ColumnCounter];
                                           trackpos[ColumnCounter]=CurrReadRow;
                                           tempptr3[1]=0x7d;
                                           tempptr3[2]=6+128;
                                           tempptr3[3]=0;
                                           tempptr3[4]=0;
                                           tempptr3[5]=remapdata[index2+1]-1;
                                           tempptr3=tempptr3+6;
                                       }
                                       if (remapdata[index2+2] < 255) {
                                           tempptr3[0]=CurrReadRow-trackpos[ColumnCounter];
                                           trackpos[ColumnCounter]=CurrReadRow;
                                           tempptr3[1]=0x7d;
                                           tempptr3[2]=4+128;
                                           tempptr3[3]=0;
                                           tempptr3[4]=0;
                                           tempptr3[5]=remapdata[index2+2]*2;
                                           tempptr3=tempptr3+6;
                                       }
                                   }
                               }
                               else {
                                 if (remapdata[index2+2] < 255) {
                                   tempptr3[0]=CurrReadRow-trackpos[ColumnCounter];
                                   trackpos[ColumnCounter]=CurrReadRow;
                                   tempptr3[1]=0x7d;
                                   tempptr3[2]=4+128;
                                   tempptr3[3]=0;
                                   tempptr3[4]=0;
                                   tempptr3[5]=remapdata[index2+2]*2;
                                   tempptr3=tempptr3+6;
                                 }
                               }

                           }
                        }

                        // Go through from RIGHT to LEFT and look for any command
                        // for which the last word isn't 255*256.  If the command
                        // is G or L, do the special code for those two commands.
                        // If anything else, just kinda shove it in.

                        for (index2=remapsize; index2 >= 0; index2=index2-5) {

                          if ((remapdata[index2+3]==7) || (remapdata[index2+3]==12)) {
                             // This is the G and L command...

                             tempptr3[0]=CurrReadRow-trackpos[ColumnCounter];
                             trackpos[ColumnCounter]=CurrReadRow;
                             tempptr3[1]=0x7d;
                             tempptr3[2]=remapdata[index2+3]+32;
                             tempptr3[3]=0;
                             tempptr3[4]=1;

                             if (remapdata[index2+1]>0) {
                                tempptr3[2]=tempptr3[2]+128;
                                tempptr3[3]=tempptr3[3]+128;
                                tempptr3[5]=remapdata[index2+4];
                                if (remapdata[index2]>253) {tempptr3[6]=0;} else {
                                   tempptr3[6]=(remapdata[index2]&15)+((remapdata[index2]>>4)*12)+13;
                                }
                                *((uint16 *)((uint8 *)tempptr3+7))=(uint16)remapdata[index2+1];
                                tempptr3=tempptr3+9;
                             }
                             else {
                                if (remapdata[index2]<254) {
                                      tempptr3[3]=tempptr3[3]+128;
                                      tempptr3[5]=remapdata[index2+4];
                                      tempptr3[6]=(remapdata[index2]&15)+((remapdata[index2]>>4)*12)+13;
                                      tempptr3=tempptr3+7;
                                }
                                else
                                {
                                      if (remapdata[index2+4] > 0) {
                                              tempptr3[2]=tempptr3[2]+128;
                                              tempptr3[5]=remapdata[index2+4];
                                              tempptr3=tempptr3+6;
                                      }
                                      else
                                      {
                                              tempptr3=tempptr3+5;
                                      }
                                }
                             }

                             if (remapdata[index2]==254) {
                                 // Note OFF, include all possible data

                                 tempptr3[0]=CurrReadRow-trackpos[ColumnCounter];
                                 trackpos[ColumnCounter]=CurrReadRow;
                                 tempptr3[1]=0x7d;
                                 tempptr3[2]=2;
                                 tempptr3[3]=0;
                                 tempptr3[4]=0;
                                 tempptr3=tempptr3+5;
                             }

                             if (remapdata[index2+2] < 255) {
                                 tempptr3[0]=CurrReadRow-trackpos[ColumnCounter];
                                 trackpos[ColumnCounter]=CurrReadRow;
                                 tempptr3[1]=0x7d;
                                 tempptr3[2]=4+128;
                                 tempptr3[3]=0;
                                 tempptr3[4]=0;
                                 tempptr3[5]=remapdata[index2+2]*2;
                                 tempptr3=tempptr3+6;
                             }

                             break;

                          }

                          if ((remapdata[index2+3]<255) || (remapdata[index2+4]>0)) {

                           tempptr3[0]=CurrReadRow-trackpos[ColumnCounter];
                           trackpos[ColumnCounter]=CurrReadRow;
                           tempptr3[1]=0x7d;
                           tempptr3[2]=remapdata[index2+3]+32;
                           tempptr3[3]=0;
                           tempptr3[4]=1;
                           if (remapdata[index2+4]>0) {
                               tempptr3[5]=remapdata[index2+4];
                               // do SHL 1 for the Xxx command in IT mode
                               if ((remapdata[index2+3]==24) && (s3mctwv>=0x1400)) {
                                  tempptr3[5] <<= 1;
                               }
                               // do SHL 1 for the Vxx command in IT mode
                               if ((remapdata[index2+3]==22) && (s3mctwv>=0x1400)) {
                                  tempptr3[5] <<= 1;
                               }
                               tempptr3[2]=tempptr3[2]+128;
                               tempptr3=tempptr3+1;
                           }
                           tempptr3=tempptr3+5;
                           break;
                          }

                        }

                        trackwri[ColumnCounter]=tempptr3;
                     }
                   }

                }

                /* COMMENTED OUT
                for (ColumnCounter=0;ColumnCounter<ChannelAmount;++ColumnCounter) {

                        tempptr=tracklistptr[counter*32+ColumnCounter];
                        if ( ((trackwri[ColumnCounter]) - (*((uint8**)(tempptr+11)))) != tracklen[ColumnCounter]) {
                                say ("An internal size prediction error has occured!!!!");
                                sprintf (&arbmessy,"Column: %d",ColumnCounter);
                                say (&arbmessy);
                                sprintf (&arbmessy,"Pattern: %d",counter);
                                say (&arbmessy);
                                sprintf (&arbmessy,"Predicted size: %d",tracklen[ColumnCounter]);
                                say (&arbmessy);
                                sprintf (&arbmessy,"Actual size: %d",((trackwri[ColumnCounter]) - (*((uint8**)(tempptr+11)))));
                                say (&arbmessy);
                                sprintf (&arbmessy,"Starting positon: %d",(*((uint8**)(tempptr+11))));
                                say (&arbmessy);
                                sprintf (&arbmessy,"Ending position: %d",(trackwri[ColumnCounter]));
                                say (&arbmessy);


                        }
                } */

                loadbufferptr = NULL;

        }

        MemServe_Free ( MemList, remaptable );
        MemServe_Free ( MemList, rowdata );
        MemServe_Free ( MemList, remapdata );

        listbufferptr = NULL;
        remaptable = NULL;
        rowdata = NULL;
        remapdata = NULL;

  /* Yes.  The S3M is now completely loaded, but we have to put at least one
     global effect into the DAM so that it knows how to output the tracks. */

        globaleffectptr=(void *)MemServe_Allocate (
                MemList,
                27,
                4,
                MEMSERVE_TEMP
                );

        if (globaleffectptr == NULL)   {
                MemServe_FlushTemp ( MemList );
                return (NULL) ;
        }
        *globefflistptr=(void *)globaleffectptr;

        globaleffectptr->ED = 0;
        globaleffectptr->AM = 1;
        globaleffectptr->F = 0;
        globaleffectptr->PMI = (void *)(((uint8 *)globaleffectptr) + sizeof(struct globaleffect));

        effectmoduleptr = (void *)globaleffectptr->PMI;

        effectmoduleptr->TM=1;
        effectmoduleptr->AA=0;
        effectmoduleptr->F=0;
        effectmoduleptr->MTWT=0;
        effectmoduleptr->RTS=0;

        MemServe_Permanent ( MemList );

        return(mainpointersptr);

}


