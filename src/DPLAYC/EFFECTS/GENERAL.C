// Procedures that process the general modules
// CHECKED


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ProcessGlobalEffects
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ProcessGlobalEffects (
        uint32 SamplesToProcess      // Amount of samples to process
        ) {

        // This goes through all GE modules and processes them.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 CurrentGM;
        uint16 EffectType;

        // АБВллллллллллллл CODE лллллллллллллВБА

        for ( CurrentGM = 0 ; CurrentGM < GMAmount.Size ; CurrentGM++ ) {

            EffectType = GMPointers[CurrentGM]->TM;

            if ( EffectType < KnownEffects ) {

                GMTable [EffectType] (
                        SamplesToProcess,
                        CurrentGM,
                        GMPointers[CurrentGM]
                        );
            }
        }

}

