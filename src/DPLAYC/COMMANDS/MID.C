// Middle layer Commands routines (MID.C)
// CHECKED


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CMDNoteOn
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void CMDNoteOn (
        uint32 Track
        ) {

        // First, read in all pertinent information
        GetCMDData ( Track );

        // Now that we have the info, let's actually do something about it.
        TrackNoteOn (
                Track,
                0
                );

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CMDNoteOff
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void CMDNoteOff (
        uint32 Track
        ) {

        GetCMDData ( Track );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CMDNoteCut
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void CMDNoteCut (
        uint32 Track
        ) {

        GetCMDData ( Track );

        ReRouter (
                Track,
                MChanNoteCut
                );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CMDFadeOff
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


void CMDFadeOff (
        uint32 Track
        ) {

        GetCMDData ( Track );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CMDVolume
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void CMDVolume (
        uint32 Track
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 RawVolume;
        uint8 VolWithFactor;

        uint32 MChan;

        // АБВллллллллллллл CODE лллллллллллллВБА


        GetCMDData ( Track );

        RawVolume = 0;
        VolWithFactor = 0;

        if ( CMDDataSize >= 1 ) {

            RawVolume = CMDData.byte[0];
            VolWithFactor = ((uint16)VolumeFactor.Current * RawVolume) >> 7;

        }

        if ( CMDPrefix & 1 ) {
            // All notes belonging to this channel

            for ( MChan = 0 ; MChan < MChanMax.Size ; MChan++ ) {

                if ( MChanRec0 [MChan] == Track ) {

                    MChanRecVol1 [MChan] = VolWithFactor;
                    MChanRecVol4 [MChan] = RawVolume;

                }
            }

            TrackRec6 [Track] = RawVolume;
            TrackRecCCm11 [Track] = RawVolume;

            return;
        }

        if ( CMDPrefix & 2 ) {

            // Last note

            if ( TrackRec1[Track] & 2 ) {

                MChanRecVol1[ TrackRec2[Track] ] = VolWithFactor;
                MChanRecVol4[ TrackRec2[Track] ] = RawVolume;
                TrackRec6[Track] = RawVolume;
                TrackRecCCm11[Track] = RawVolume;
            }

            return;

        }

        for ( MChan = 0 ; MChan < MChanMax.Size ; MChan++ ) {

            if ( MChanRec0[MChan] == Track ) {

                if ( MChanRecFrq1[MChan] == CMDNoteToAffect ) {

                    MChanRecVol1[MChan] = VolWithFactor;
                    MChanRecVol4[MChan] = RawVolume;
                    TrackRec6[Track] = RawVolume;
                    TrackRecCCm11[Track] = RawVolume;
                }
            }
        }

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CMDPanning
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void CMDPanning (
        uint32 Track
        ) {

        GetCMDData ( Track );

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CMDSampInst
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void CMDSampInst (
        uint32 Track
        ) {

        GetCMDData ( Track );

        SetSampInst ( Track );

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// CMDNull
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void CMDNull (
        uint32 Track
        ) {

        GetCMDData ( Track );

        GetOldData (
                Track,
                CMDType
                );

}
