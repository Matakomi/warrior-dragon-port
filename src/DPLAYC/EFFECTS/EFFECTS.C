// Routines pertaining to effects
// CHECKED


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// INCLUDED FILES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#include "type1.c"
#include "type2.c"
#include "type3.c"
#include "general.c"



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GlobalEffectsUnInit
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void GlobalEffectsUnInit () {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 CurrentGGMIB;
        uint32 CurrentSGMIB;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Uninitialize the global effects buffers if they're not already

        EDSH_DestroyDMX (
                &GEArrays,
                MemoryList
                );

        EDSH_DestroyDMX (
                &GMArrays,
                MemoryList
                );


        if ( GGMIBBuffer != NULL ) {
            for ( CurrentGGMIB = 0 ; CurrentGGMIB < GGMIBAmount.Size ; CurrentGGMIB++ ) {
                MemServe_Free (
                        MemoryList,
                        GGMIBBuffer[CurrentGGMIB]
                        );
            }
        }

        EDSH_DestroyDMX (
                &GGMIBArrays,
                MemoryList
                );

        GGMIBAmount.Size = 0;

        if ( SGMIBBuffer != NULL ) {
            for ( CurrentSGMIB = 0 ; CurrentSGMIB < SGMIBAmount.Size ; CurrentSGMIB++ ) {
                MemServe_Free (
                        MemoryList,
                        SGMIBBuffer[CurrentSGMIB]
                        );
            }
        }

        EDSH_DestroyDMX (
                &SGMIBArrays,
                MemoryList
                );

        SGMIBAmount.Size = 0;

        MemServe_Free (
                MemoryList,
                GMDefinitions
                );

        GMDefinitions = NULL;

        MemServe_Free (
                MemoryList,
                MOBBuffer
                );

        MOBBuffer = 0;
        MOBFlags = 0;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GlobalEffectsInit
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 GlobalEffectsInit () {

        // Prepare global effects buffers
        // Returns TRUE if failed

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 LoopCounter;

        uint32 SeekUpEffect;
        uint32 SeekUpGMList;
        uint32 SeekUpGMTWTList;
        uint32 TotalInternalGMSize;
        uint32 CurrentEffectID;
        uint32 ModulesToProcess;
        uint32 OldModuleID;
        effectmodule * CurrentExternalModule;
        internalmodule * CurrentInternalModule;
        uint32 CurrentGGMIB;
        uint32 CurrentSGMIB;
        uint32 AttributeCounter;
        uint32 TotalOutputModules;

        // АБВллллллллллллл CODE лллллллллллллВБА

        GlobalEffectsUnInit ();

        // ллл Count the amount of global effects (highest definition #) ллл

        if ( globeffamount == 0 ) { return 0; }

        GEAmount.Size = 0;

        for ( LoopCounter = 0 ; LoopCounter < globeffamount ; LoopCounter++ ) {

            if ( globefflistptr[LoopCounter]->ED > GEAmount.Size ) {
                GEAmount.Size = globefflistptr[LoopCounter]->ED;
            }

        }

        GEAmount.Size += 1;

        // ллл Generate GEArrays DMX ллл

        if ( EDSH_CreateDMX ( &GEArrays, MemoryList, TRUE ) ) {
                return 1;
        }

        // ллл Now count the sum of the amount of modules in all effects ллл

        GMAmount.Size = 0;

        for ( LoopCounter = 0 ; LoopCounter < globeffamount ; LoopCounter++ ) {

            GMAmount.Size += globefflistptr[LoopCounter]->AM;

        }

        if ( GMAmount.Size == 0 ) { return 0; }

        if ( EDSH_CreateDMX ( &GMArrays, MemoryList, TRUE ) ) {
                MemServe_FlushTemp ( MemoryList );
                return 1;
        }


        // ллл Copy modules from effects to GM list and set GEModule array,
        // and tally up the size of the internal module definitions ллл

        SeekUpGMList = 0;               // Current Offset in GM List
        TotalInternalGMSize = 0;        // Current Tallying size of Modules

        // loop called per effect
        for ( SeekUpEffect = 0 ; SeekUpEffect < globeffamount ; SeekUpEffect++ ) {

            CurrentEffectID = globefflistptr[SeekUpEffect]->ED;
            ModulesToProcess = globefflistptr[SeekUpEffect]->AM;
            CurrentExternalModule = globefflistptr[SeekUpEffect]->PMI;

            // Set the initial module number for the effect in the internal list
            GEModule[CurrentEffectID] = SeekUpGMList;

            // Set an extra counter so effects remember their original numbers
            OldModuleID = 0;

            for ( ; ModulesToProcess > 0 ; ModulesToProcess-- ) {

                GMGE [SeekUpGMList] = CurrentEffectID;
                GMOriginal [SeekUpGMList] = OldModuleID;

                TotalInternalGMSize += CurrentExternalModule->AA * 2;
                TotalInternalGMSize += sizeof (internalmodule);
                CurrentExternalModule = (void *)((uint16 *)CurrentExternalModule + CurrentExternalModule->AA);
                CurrentExternalModule++;

                SeekUpGMList++;
                OldModuleID++;
            }
        }

        // ллл Allocate and copy modules ллл

        GMDefinitions = MemServe_Allocate (
                MemoryList,
                TotalInternalGMSize,
                4,
                TRUE
                );
        if ( GMDefinitions == NULL ) {
                MemServe_FlushTemp ( MemoryList );
                return 1;
        }

        // Copy modules from effects to GMDefinitions, and count the total
        // amount of specific buffers, and the highest amount of general
        // buffers at the same time

        GGMIBAmount.Size = 0;
        SGMIBAmount.Size = 0;

        SeekUpGMList = 0;               // Current Offset in GM List
        CurrentInternalModule = GMDefinitions;

        for ( SeekUpEffect = 0 ; SeekUpEffect < globeffamount ; SeekUpEffect++ ) {

            ModulesToProcess = globefflistptr[SeekUpEffect]->AM;
            CurrentExternalModule = globefflistptr[SeekUpEffect]->PMI;

            CurrentGGMIB = 0;

            if ( ModulesToProcess > 0 ) {

                // This is the first module for this effect.
                // Force it to use a specific buffer.
                CurrentExternalModule->F |= 1;

                for ( ; ModulesToProcess > 0 ; ModulesToProcess-- ) {

                    GMPointers[SeekUpGMList] = CurrentInternalModule;

                    // Copy type of module
                    CurrentInternalModule->TM = CurrentExternalModule->TM;

                    // Copy amount of attributes and flags
                    CurrentInternalModule->AA = CurrentExternalModule->AA;
                    CurrentInternalModule->F = CurrentExternalModule->F;

                    // Copy untranslated "module to write to" (temporarily)
                    CurrentInternalModule->MTWT = CurrentExternalModule->MTWT;

                    if ( CurrentExternalModule->F & 1 ) {

                        // Copy "required trailor size" (temporarily)
                        CurrentInternalModule->ABUFF = CurrentExternalModule->RTS;
                        SGMIBAmount.Size++;

                    } else {

                        // Set associated general buffer
                        CurrentInternalModule->ABUFF = CurrentGGMIB;
                        CurrentGGMIB++;

                    }

                    // Copy attributes and seek to next module
                    AttributeCounter = CurrentExternalModule->AA;

                    for ( ; AttributeCounter > 0 ; AttributeCounter-- ) {

                        CurrentInternalModule->ATT[0] = CurrentExternalModule->ATT[0];
                        CurrentInternalModule = (void *)((uint16 *)CurrentInternalModule + 1);
                        CurrentExternalModule = (void *)((uint16 *)CurrentExternalModule + 1);

                    }

                    CurrentInternalModule++;
                    CurrentExternalModule++;

                    SeekUpGMList++;

                }
            }

            GGMIBAmount.Size = CurrentGGMIB;

        }

        // ллл Remap "module to write to" to internal reference ллл

        for ( SeekUpGMList = 0 ; SeekUpGMList < GMAmount.Size ; SeekUpGMList++ ) {

            // For each GM, seek through the GM list to find its MTWT
            for ( SeekUpGMTWTList = 0 ; SeekUpGMTWTList < GMAmount.Size ; SeekUpGMTWTList++ ) {

                if ( GMGE [SeekUpGMList] == GMGE [SeekUpGMTWTList] ) {

                    if ( GMPointers[SeekUpGMList]->MTWT == GMOriginal [SeekUpGMTWTList] ) {

                        // Match!
                        GMPointers[SeekUpGMList]->MTWT = SeekUpGMTWTList;
                    }
                }
            }
        }

        // ллл Allocate the specific or general buffers ллл

        // Allocate GGMIB section and required buffers

        if ( EDSH_CreateDMX ( &GGMIBArrays, MemoryList, TRUE ) ) {
            MemServe_FlushTemp ( MemoryList );
            return 1;
        }

        for ( CurrentGGMIB = 0 ; CurrentGGMIB < GGMIBAmount.Size ; CurrentGGMIB++ ) {

            GGMIBBuffer [CurrentGGMIB] = MemServe_Allocate (
                    MemoryList,
                    InputSize << 3,
                    4,
                    TRUE
                    );
            if ( GGMIBBuffer [CurrentGGMIB] == NULL ) {
                MemServe_FlushTemp ( MemoryList );
                return 1;
            }

        }

        // Allocate SGMIB section and required buffers

        if ( EDSH_CreateDMX ( &SGMIBArrays, MemoryList, TRUE ) ) {
            MemServe_FlushTemp ( MemoryList );
            return 1;
        }

        CurrentSGMIB = 0;           // Current specific buffer

        for ( SeekUpGMList = 0 ; SeekUpGMList < GMAmount.Size ; SeekUpGMList++ ) {

            if ( (GMOriginal[SeekUpGMList] == 0) || (GMPointers[SeekUpGMList]->F & 1) ) {

                // Assign a specific buffer to this module

                GMPointers[SeekUpGMList]->F |= 1;

                SGMIBSize [CurrentSGMIB] = GMPointers[SeekUpGMList]->ABUFF;
                SGMIBSize [CurrentSGMIB] += InputSize;
                SGMIBSize [CurrentSGMIB] <<= 3;
                SGMIBEffectOwner [CurrentSGMIB] = GMGE [SeekUpGMList];
                SGMIBModuleOwner [CurrentSGMIB] = GMOriginal [SeekUpGMList];

                SGMIBBuffer [CurrentSGMIB] = MemServe_Allocate (
                        MemoryList,
                        SGMIBSize [CurrentSGMIB],
                        4,
                        TRUE
                        );
                if ( SGMIBBuffer [CurrentSGMIB] == NULL ) {
                    MemServe_FlushTemp ( MemoryList );
                    return 1;
                }

                GMPointers[SeekUpGMList]->ABUFF = CurrentSGMIB;

                CurrentSGMIB++;
            }
        }

        // ллл Allocate the Master Output Buffer ллл

        // More than one output module in GM list?
        // If yes, allocate output buffer
        // If not, set flag saying that there is none

        TotalOutputModules = 0;

        for ( SeekUpGMList = 0 ; SeekUpGMList < GMAmount.Size ; SeekUpGMList++ ) {

            if ( GMPointers[SeekUpGMList]->TM == 1 ) {
                TotalOutputModules++;
            }

        }

        if ( TotalOutputModules < 2 ) {

            // We do not need a master output buffer
            MOBFlags |= 2;

        } else {

            // We need a master output buffer
            MOBFlags &= ~2;

        }

        // Allocate one no matter what, we can use it for pre-mixing

        MOBBuffer = MemServe_Allocate (
                MemoryList,
                InputSize << 3,
                4,
                TRUE
                );
        if ( MOBBuffer == NULL ) {
            MemServe_FlushTemp ( MemoryList );
            return 1;
        }

        MemServe_Permanent ( MemoryList );

        return 0;

}


