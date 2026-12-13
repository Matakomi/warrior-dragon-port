// Middle layer Commands routines pertaining to Impulse Tracker emulation
// command routines (MIDIT.C)
// CHECKED


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITNewSpeed
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITNewSpeed (
        uint32 Track
        ) {

        // New speed!  The way this works is:
        // ticksleft= ticksleft - currspeed + newspeed
        // if ticksleft < 1 then ticksleft = 1
        // currspeed = newspeed

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 NewSpeed;

        // АБВллллллллллллл CODE лллллллллллллВБА


        GetCMDData ( Track );

        GetOldData (
                Track,
                33
                );

        if ( CMDDataSize < 1 ) {
            return;
        }

        if ( CMDData.byte[0] == 0 ) {
            return;
        }

        NewSpeed = (uint32)CMDData.byte[0] * 6;
        TicksLeft += (NewSpeed - CurrSpeed);

        if ( TicksLeft < 1 ) {
            TicksLeft = 1;
        }

        CurrSpeed = NewSpeed;

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITPatBranch
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITPatBranch (
        uint32 Track
        ) {

        // Pattern branch!  Bxx

        GetCMDData ( Track );

        GetOldData (
                Track,
                34
                );

        BreakCode.Order = (uint32)CMDData.byte[0] + 1;

        SaveGCommand ( 34 );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITPatBreak
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITPatBreak (
        uint32 Track
        ) {

        // Pattern break!  Cxx

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 NextRow;

        // АБВллллллллллллл CODE лллллллллллллВБА


        GetCMDData ( Track );

        GetOldData (
                Track,
                35
                );

        NextRow = CMDData.byte[0] & 15;
        NextRow += ( CMDData.byte[0] >> 4 ) * 10;

        if ( VersionEmulation == 3 ) {

            // DO THIS UNDER IT MODE ONLY
            if ( NextRow >= 64 ) {

                NextRow = 0;

            }

        }

        BreakCode.Row = NextRow + 1;

        SaveGCommand ( 35 );

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITNewTempo
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITNewTempo (
        uint32 Track
        ) {

        // New tempo!

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 TocksRatio;
        uint8 TocksSign;

        // АБВллллллллллллл CODE лллллллллллллВБА

        GetCMDData ( Track );

        GetOldData (
                Track,
                52
                );

        if ( VersionEmulation == 3 ) {

            if ( CMDData.byte[0] < 0x20 ) {

                SaveGCommand ( 52 );

                return;
            }

        } else {

            // ST3 emulation

            if ( CMDData.byte[0] < 0x21 ) {

                return;

            }

        }

        // Set Current Tempo and adjust other timing values

        CurrTempo = 600000000 / CMDData.byte[0];

        if ( TocksLeft < 0 ) {
            TocksSign = 1;
            TocksLeft = 0 - TocksLeft;
        } else {
            TocksSign = 0;
        }

        TocksRatio = ((uint64)TocksLeft << 16) / Tocks;
        Tocks = (((uint64)ClockDiv * 1440000) << 16 ) / CurrTempo;
        TocksLeft = ((uint64)Tocks * TocksRatio) >> 16;

        if ( TocksSign == 1 ) {
            TocksLeft = 0 - TocksLeft;
        }



}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITNewTempoRep
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITNewTempoRep (
        uint32 MChan,
        uint32 CMDSlot
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 TempoBPM;     // BPM of tempo x4 for extra precision
        uint32 TocksRatio;
        uint8 TocksSign;

        // АБВллллллллллллл CODE лллллллллллллВБА


        CMDData.dword = GCommands2 [CMDSlot];

        if ( CurrSpeed == TicksLeft ) {

            // Special action for the first frame!

            return;

        } else {

            // Quit if not on a frame border

            if ( (CurrSpeed - TicksLeft) % 6 ) {
                return;
            }

            // Processing a nonzero frame

            TempoBPM = 2400000000 / CurrTempo;

            if ( (CMDData.byte[0] & 240) == 16 ) {

                TempoBPM += ( CMDData.byte[0] & 15 ) << 2;

            } else {

                TempoBPM -= ( CMDData.byte[0] & 15 ) << 2;

            }

            if ( TempoBPM <= (32 * 4) ) {

                TempoBPM = 32 * 4;

            }

            if ( TempoBPM >= (255 * 4) ) {

                TempoBPM = 255 * 4;

            }


            // Set Current Tempo and adjust other timing values

            CurrTempo = 2400000000 / TempoBPM;

            if ( TocksLeft < 0 ) {
                TocksSign = 1;
                TocksLeft = 0 - TocksLeft;
            } else {
                TocksSign = 0;
            }

            TocksRatio = ((uint64)TocksLeft << 16) / Tocks;
            Tocks = (((uint64)ClockDiv * 1440000) << 16 ) / CurrTempo;
            TocksLeft = ((uint64)Tocks * TocksRatio) >> 16;

            if ( TocksSign == 1 ) {
                TocksLeft = 0 - TocksLeft;
            }

        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITVolSlideInit         ( used by:  ITVolSlide, ITKxy, ITLxy )
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITVolSlideInit (
        uint32 Track
        ) {

        CMDData.byte[1] = CMDPrefix;
        CMDData.word[1] = Track;

        SaveGCommand ( 36 );
}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITVolSlide
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITVolSlide (
        uint32 Track
        ) {

        // Volume slide Dxy command

        GetCMDData ( Track );

        GetOldData (
                Track,
                36
                );

        ITVolSlideInit ( Track );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITVolSlideMainMC       ( used by:  ITVolSlideRepMC )
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITVolSlideMainMC (
        uint32 MChan
        ) {

        // Main volume sliding routine

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint16 Volume;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Is this a fine slide up?  If so, quit

        if ( (CMDData.byte[0] & 15) == 15 ) {
            if ( CMDData.byte[0] & 240 ) {
                return;
            }
        }


        // Is this a fine slide down?  If so, quit

        if ( (CMDData.byte[0] >> 4) == 15 ) {
            if ( CMDData.byte[0] & 15 ) {
                return;
            }
        }


        if ( VersionEmulation == 3 ) {

            // IT EMULATION ONLY

            if ( (CMDData.byte[0] & 15) == 0 ) {

                goto ITVolSlideMainMC_SlideUp;
            }

            if ( (CMDData.byte[0] >> 4) == 0 ) {

                goto ITVolSlideMainMC_SlideDown;
            }

        } else {

            // ST3 EMULATION ONLY

            if ( CMDData.byte[0] & 15 ) {

                goto ITVolSlideMainMC_SlideDown;
            }

            if ( CMDData.byte[0] >> 4 ) {

                goto ITVolSlideMainMC_SlideUp;
            }

        }

        return;

ITVolSlideMainMC_SlideUp:

        Volume = MChanRecVol4[MChan] + (CMDData.byte[0] >> 4) * 2;

        if ( Volume >= 128 ) {
            Volume = 128;
        }

        MChanRecVol1 [MChan] = ((uint16)Volume * VolumeFactor.Current) >> 7;
        MChanRecVol4 [MChan] = Volume;

        return;


ITVolSlideMainMC_SlideDown:

        Volume = MChanRecVol4[MChan] - (CMDData.byte[0] & 15) * 2;

        Volume &= (uint16)~Volume >> 8;

        MChanRecVol1 [MChan] = ((uint16)Volume * VolumeFactor.Current) >> 7;
        MChanRecVol4 [MChan] = Volume;

        return;

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITVolSlideRepMC        ( used by:  ITVolSlideRep )
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITVolSlideRepMC (
        uint32 MChan
        ) {

        // Volume slide called each tick

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint16 Volume;

        // АБВллллллллллллл CODE лллллллллллллВБА


        if ( CurrSpeed == TicksLeft ) {

            // Special action for the first frame!

            if ( (CMDData.byte[0] & 15) == 15 ) {

                if ( CMDData.byte[0] & 240 ) {

                    // Fine slide up

                    Volume = MChanRecVol4[MChan] + ( CMDData.byte[0] >> 4 ) * 2;

                    if ( Volume >= 128 ) {
                        Volume = 128;
                    }

                    MChanRecVol1 [MChan] = ((uint16)Volume * VolumeFactor.Current) >> 7;
                    MChanRecVol4 [MChan] = Volume;

                    return;
                }
            }

            if ( (CMDData.byte[0] >> 4) == 15 ) {

                if ( CMDData.byte[0] & 15 ) {

                    // Fine slide down

                    Volume = MChanRecVol4[MChan] - (CMDData.byte[0] & 15) * 2;

                    Volume &= (uint16)~Volume >> 8;

                    MChanRecVol1 [MChan] = ((uint16)Volume * VolumeFactor.Current) >> 7;
                    MChanRecVol4 [MChan] = Volume;

                    return;

                }

            }

            // Do a normal volume slide frame if the flag says to do it.

            if (    (CMDData.byte[0] == 0x0F) ||
                    (CMDData.byte[0] == 0xF0) ||
                    ((variablesptr->F2 & 8) == 0)
                    ) {

                        ITVolSlideMainMC ( MChan );
            }

        } else {

            // If on a frame border, call ITVolSlideMainMC

            if ( (CurrSpeed - TicksLeft) % 6 ) {
                return;
            }

            ITVolSlideMainMC ( MChan );

        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITVolSlideMain         ( used by:  ITVolSlideRep )
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITVolSlideMain (
        uint32 Track
        ) {

        // Main volume sliding routine

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint16 Volume;

        // АБВллллллллллллл CODE лллллллллллллВБА


        // Is this a fine slide up?  If so, quit
        if ( (CMDData.byte[0] & 15) == 15 ) {
            if ( CMDData.byte[0] & 240 ) {
                return;
            }
        }

        // Is this a fine slide down?  If so, quit
        if ( (CMDData.byte[0] >> 4) == 15 ) {
            if ( CMDData.byte[0] & 15 ) {
                return;
            }
        }

        if ( VersionEmulation == 3 ) {

            // IT EMULATION ONLY

            if ( (CMDData.byte[0] & 15) == 0 ) {
                goto ITVolSlideMain_SlideUp;
            }

            if ( (CMDData.byte[0] >> 4) == 0 ) {
                goto ITVolSlideMain_SlideDown;
            }

        } else {

            // ST3 EMULATION ONLY

            if ( CMDData.byte[0] & 15 ) {
                goto ITVolSlideMain_SlideDown;
            }

            if ( CMDData.byte[0] >> 4 ) {
                goto ITVolSlideMain_SlideUp;
            }

        }

        return;

ITVolSlideMain_SlideUp:

        Volume = TrackRec6[Track] + (CMDData.byte[0] >> 4) * 2;

        if ( Volume >= 128 ) {
            Volume = 128;
        }

        TrackRec6 [Track] = Volume;

        return;


ITVolSlideMain_SlideDown:

        Volume = TrackRec6[Track] - (CMDData.byte[0] & 15) * 2;

        Volume &= (uint16)~Volume >> 8;

        TrackRec6 [Track] = Volume;

        return;
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITVolSlideRep
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITVolSlideRep (
        uint32 MChan,
        uint32 CMDSlot
        ) {

        // Volume slide for track's previous volume called each tick

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint16 Volume;
        uint32 Track;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Unpack command data from the extra data storage area

        CMDData.dword = GCommands2 [CMDSlot];

        CMDPrefix = CMDData.byte[1];
        Track = CMDData.word[1];


        // Process the volume slide

        if ( CurrSpeed == TicksLeft ) {

            // Special action for the first frame!

            if ( (CMDData.byte[0] & 15) == 15 ) {

                // This is either a fine slide up or 0F
                if ( CMDData.byte[0] & 240 ) {

                    // This is definitely a fine slide up

                    Volume = TrackRec6[Track] + (CMDData.byte[0] >> 4) * 2;

                    if ( Volume >= 128 ) {
                        Volume = 128;
                    }

                    TrackRec6 [Track] = Volume;

                    ReRouter (
                            Track,
                            ITVolSlideRepMC
                            );

                    return;
                }
            }

            if ( (CMDData.byte[0] >> 4) == 15 ) {

                // This is either a fine slide down or an F0
                if ( CMDData.byte[0] & 15 ) {

                    // This is definitely a fine slide down

                    Volume = TrackRec6[Track] - (CMDData.byte[0] & 15) * 2;

                    Volume &= (uint16)~Volume >> 8;

                    TrackRec6 [Track] = Volume;

                    ReRouter (
                            Track,
                            ITVolSlideRepMC
                            );

                    return;
                }
            }

            // It was not a fine slide.

            // Do a normal volume slide frame if the flag says to do it.

            if (    (CMDData.byte[0] == 0x0F) ||
                    (CMDData.byte[0] == 0xF0) ||
                    ((variablesptr->F2 & 8) == 0)
                    ) {

                        ITVolSlideMain ( Track );
            }

        } else {

            // Call main IT volume slide command if on a frame border

            if ( (CurrSpeed - TicksLeft) % 6 ) {
                return;
            }

            ITVolSlideMain ( Track );

        }

        ReRouter (
                Track,
                ITVolSlideRepMC
                );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITNewPan_SetNewPan     ( used by:  ITNewPan )
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITNewPan_SetNewPan (
        uint32 MChan
        ) {

        MChanRecPan1 [MChan] = CMDData.byte[0] >> 1;

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITNewPan
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITNewPan (
        uint32 Track
        ) {

        // Change panning position for track

        GetCMDData ( Track );

        GetOldData (
                Track,
                56
                );

        if ( VersionEmulation == 3 ) {

            TrackRec4 [Track] = CMDData.byte[0] >> 1;

            ReRouter (
                    Track,
                    ITNewPan_SetNewPan
                    );

        }

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITSlideDown
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITSlideDown (
        uint32 Track
        ) {

        // Exx command

        GetCMDData ( Track );

        GetOldData (
                Track,
                37
                );

        SaveCommand (
                Track,
                37
                );
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITSlideDownRep
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITSlideDownRep (
        uint32 MChan,
        uint32 CMDSlot
        ) {

        // Exx command repetition

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 SlideAmount;
        uint32 PeriodFRQ;
        uint32 HZ;

        // АБВллллллллллллл CODE лллллллллллллВБА

        CMDData.dword = MChanRecCom2ACS ( MChan, CMDSlot );


        if ( CurrSpeed == TicksLeft ) {

            // Special action for the first frame!

            if ( CMDData.byte[0] >= 0xF0 ) {

                SlideAmount = (CMDData.byte[0] & 15) << 2;

                goto ITSlideDownRep_SlideDown;

            }

            if ( CMDData.byte[0] >= 0xE0 ) {

                SlideAmount = CMDData.byte[0] & 15;

                goto ITSlideDownRep_SlideDown;

            }

        } else {

            if ( (CurrSpeed - TicksLeft) % 6 ) {
                return;
            }

            // Non-Zero frames

            if ( CMDData.byte[0] >= 0xE0 ) {
                return;
            }

            SlideAmount = CMDData.byte[0] << 2;

            goto ITSlideDownRep_SlideDown;

        }

        return;

ITSlideDownRep_SlideDown:

        PeriodFRQ = 3665166336 / MChanRecFrq2[MChan];
        PeriodFRQ += SlideAmount;

        PeriodFRQ = ITEmulationApplyLimit ( PeriodFRQ );

        if ( PeriodFRQ == 0 ) {

            MChanStopMixing ( MChan );

        } else {

            HZ = 3665166336 / PeriodFRQ;

            MChanRecFrq2 [MChan] = HZ;
            TrackRec7 [ MChanRec0[MChan] ] = HZ;
            MChanRecFrq3 [MChan] = ((uint64)HZ << 8) / PlaybackHZ;

        }
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITSlideUp
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITSlideUp (
        uint32 Track
        ) {

        // Fxx command

        GetCMDData ( Track );

        GetOldData (
                Track,
                38
                );

        SaveCommand (
                Track,
                38
                );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITSlideUpRep
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITSlideUpRep (
        uint32 MChan,
        uint32 CMDSlot
        ) {

        // Fxx command repetition

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 SlideAmount;
        uint32 PeriodFRQ;
        uint32 HZ;

        // АБВллллллллллллл CODE лллллллллллллВБА

        CMDData.dword = MChanRecCom2ACS ( MChan, CMDSlot );


        if ( CurrSpeed == TicksLeft ) {

            // Special action for the first frame!

            if ( CMDData.byte[0] >= 0xF0 ) {

                SlideAmount = (CMDData.byte[0] & 15) << 2;

                goto ITSlideUpRep_SlideUp;

            }

            if ( CMDData.byte[0] >= 0xE0 ) {

                SlideAmount = CMDData.byte[0] & 15;

                goto ITSlideUpRep_SlideUp;

            }

        } else {

            if ( (CurrSpeed - TicksLeft) % 6 ) {
                return;
            }

            // Non-Zero frames

            if ( CMDData.byte[0] >= 0xE0 ) {
                return;
            }

            SlideAmount = CMDData.byte[0] << 2;

            goto ITSlideUpRep_SlideUp;

        }

        return;

ITSlideUpRep_SlideUp:

        PeriodFRQ = 3665166336 / MChanRecFrq2[MChan];
        PeriodFRQ -= SlideAmount;

        PeriodFRQ = ITEmulationApplyLimit ( PeriodFRQ );

        if ( PeriodFRQ == 0 ) {

            MChanStopMixing ( MChan );

        } else {

            HZ = 3665166336 / PeriodFRQ;

            MChanRecFrq2 [MChan] = HZ;
            TrackRec7 [ MChanRec0[MChan] ] = HZ;
            MChanRecFrq3 [MChan] = ((uint64)HZ << 8) / PlaybackHZ;
        }
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITSetOffset_NewOffset      ( used by:  ITSetOffset )
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITSetOffset_NewOffset (
        uint32 MChan
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 Track;
        uint32 NewOffset;
        void * OldOffset;
        sample * SamplePTR;

        uint32 LoopSize;
        uint32 LoopBegin;
        uint32 CurrPosInLoop;

        // АБВллллллллллллл CODE лллллллллллллВБА


        Track = MChanRec0 [MChan];

        NewOffset = ( TrackRecCCm4[Track] & 15 ) << 16;
        NewOffset += CMDData.byte[0] << 8;

        SamplePTR = MChanRecSmp7 [MChan];

        if (    ( MChanRecSmp0 [MChan] != SamplePTR->PRSD ) ||
                ( MChanRecSmp1 [MChan] != 0 )
                ) {
                    // Act only if at the beginning of the sample
                    return;
        }

        OldOffset = MChanRecSmp0 [MChan];

        MChanRecSmp0 [MChan] = (uint8 *)SamplePTR->PRSD + NewOffset;
        MChanRecSmp1 [MChan] = 0;

        // Now set it to perform volume ramping
        MChanCurrentVolume[MChan].Left = 0;
        MChanCurrentVolume[MChan].Right = 0;
        MChanDeltaVolume[MChan].Left = 0;
        MChanDeltaVolume[MChan].Right = 0;

        // Check song variables to decide what to do if too high

        if ( (variablesptr->F4 & 3) == 0 ) {

            // If higher than end of sample, undo

            if ( MChanRecSmp3[MChan] > (uint32) MChanRecSmp0[MChan] ) {
                return;
            }

            MChanRecSmp0[MChan] = OldOffset;

            return;

        }

        if (    ( (variablesptr->F4 & 3) == 2 ) ||
                ( (MChanRecSmp4[MChan] & 16) == 0 )
                ) {

                // No loop.

                // If higher than end of sample, end mixing

                if ( MChanRecSmp3[MChan] <= (uint32)MChanRecSmp0[MChan] ) {

                    MChanStopMixing ( MChan );

                }

                return;

        }

        // Find out where the end of the loop is

        if ( MChanRecSmp3[MChan] > (uint32)MChanRecSmp0[MChan] ) {
            return;
        }

        LoopSize = MChanRecSmp2[MChan];
        LoopBegin = MChanRecSmp3[MChan] - LoopSize;
        CurrPosInLoop = (uint32) MChanRecSmp0[MChan] - LoopBegin;

        // New position = LoopBegin + ( CurrPosInLoop % LoopSize )

        MChanRecSmp0[MChan] = (void *)(LoopBegin + ( CurrPosInLoop % LoopSize ));

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITSetOffset
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITSetOffset (
        uint32 Track
        ) {

        // Oxx command

        GetCMDData ( Track );

        GetOldData (
                Track,
                47
                );

        ReRouter (
                Track,
                ITSetOffset_NewOffset
                );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITVibratoInit      ( used by :  ITVibrato, ITKxy )
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITVibratoInit (
        uint32 Track
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 CommandSlot;
        uint32 OldData;
        uint32 OldDataMask;
        uint8 * WriteSlotInfo;
        uint8 SlotsToWriteTo;
        uint32 SpecifiedData;


        // АБВллллллллллллл CODE лллллллллллллВБА


        // ллл First, we will get the old data and store the command memory ллл

        CommandSlot = ReadCMDMapBuffer[40];
        OldData = 0;

        if ( CommandSlot != 0xFF ) {

            OldData = TrackRecCom1ACS ( Track, CommandSlot );

        }

        // OldData is now the old data.  Get a bitmask of what wasn't specified

        OldDataMask = ~DataSizeMaskTable[CMDDataSize];

        if ( (CMDData.byte[0] & 240) == 0 ) {

            // First 4 bits weren't included, so copy just them
            OldDataMask |= 240;

        }

        if ( VersionEmulation == 3 ) {

            // DO THIS FOR IMPULSE TRACKER COMMAND MODE ONLY

            if ( (CMDData.byte[0] & 15) == 0 ) {

                // Last 4 bits weren't included, so copy just them
                OldDataMask |= 15;
            }
        }

        // Zero out what wasn't specified in CMDData
        CMDData.dword &= DataSizeMaskTable[CMDDataSize];
        SpecifiedData = CMDData.dword;

        // Keep what wasn't specified in OldData
        OldData &= OldDataMask;
        CMDData.dword |= OldData;

        // Now AND all write-to data records by OldDataMask and OR them
        // by SpecifiedData

        if ( VersionEmulation == 3 ) {
            WriteSlotInfo = WriteCMDMapRef [40];
        } else {
            WriteSlotInfo = WriteCMDMapRef [33];
        }

        if ( WriteSlotInfo != NULL ) {

            // Now AND all write-to data records by OldDataMask and OR them
            // by SpecifiedData

            SlotsToWriteTo = *WriteSlotInfo;

            for ( ; SlotsToWriteTo > 0 ; SlotsToWriteTo-- ) {

                WriteSlotInfo++;
                TrackRecCom1ACS ( Track, *WriteSlotInfo ) &= OldDataMask;
                TrackRecCom1ACS ( Track, *WriteSlotInfo ) |= SpecifiedData;
            }
        }

        // ллл Now pack away the data and save the command for repetition ллл

        CMDData.byte[1] = CMDDataSize;
        SaveCommand (
                Track,
                40
                );

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITVibrato
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITVibrato (
        uint32 Track
        ) {

        // Hxy command

        GetCMDData ( Track );

        TrackRecCCm6 [ Track ] &= ~64;

        ITVibratoInit ( Track );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITVibratoRep
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITVibratoRep (
        uint32 MChan,
        uint32 CMDSlot
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 Track;
        uint32 WaveForm;
        sint32 WavePosition;
        uint8 VibratoShift;
        uint32 WaveIndex;
        uint32 CMDDataBackup;

        // АБВллллллллллллл CODE лллллллллллллВБА


        CMDData.dword = MChanRecCom2ACS ( MChan, CMDSlot );

        if ( CurrSpeed == TicksLeft ) {

            // Special action for the first frame!

            Track = MChanRec0 [MChan];

            if ( VersionEmulation == 3 ) {

                if ( MChanRecSmp0[MChan] == MChanRecSmp7[MChan]->PRSD ) {

                    if ( MChanRecSmp1[MChan] == 0 ) {

                        // We are at the beginning of the sample
                        TrackRecCCm1[Track] = 0;
                    }
                }
            }

            WaveForm = TrackRecCCm5[Track] & 3;

            if ( WaveForm == 3 ) {

                CB_GetRand ( &WavePosition );

                WavePosition &= 511;
                WavePosition -= 255;

            } else {

                VibratoShift = 0;

                if ( VersionEmulation == 3 ) {

                    WaveForm += 4;
                    VibratoShift = 2;

                }

                WaveIndex = TrackRecCCm1[Track] << VibratoShift;

                WavePosition = vibtab[WaveForm][WaveIndex];

            }

            WavePosition *= CMDData.byte[0] & 15;
            WavePosition >>= VibShiftTab[variablesptr->F1 & 3];

            MChanRecCom3ACS ( MChan, CMDSlot ) = WavePosition;

        } else {

            if ( (CurrSpeed - TicksLeft) % 6 ) { return; }

            // Non-Zero frames

            // store command data properly since we've made it this far

            Track = MChanRec0 [MChan];

            if ( VersionEmulation != 3 ) {

                CMDDataBackup = CMDData.dword;
                CMDDataSize = CMDData.byte[1];

                GetOldData(
                        Track,
                        40
                        );

                CMDData.dword = CMDDataBackup;

            }

            TrackRecCCm1[Track] += CMDData.byte[0] >> 4;
            TrackRecCCm1[Track] &= 63;

            WaveForm = TrackRecCCm5[Track] & 3;

            if ( WaveForm == 3 ) {

                CB_GetRand ( &WavePosition );

                WavePosition &= 511;
                WavePosition -= 255;

            } else {

                VibratoShift = 0;

                if ( VersionEmulation == 3 ) {

                    WaveForm += 4;
                    VibratoShift = 2;

                }

                WaveIndex = TrackRecCCm1[Track] << VibratoShift;

                WavePosition = vibtab[WaveForm][WaveIndex];

            }

            WavePosition *= CMDData.byte[0] & 15;
            WavePosition >>= VibShiftTab[variablesptr->F1 & 3];

            MChanRecCom3ACS ( MChan, CMDSlot ) = WavePosition;
        }
}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITFVibratoInit     ( used by :  ITFVibrato, ITKxy )
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITFVibratoInit (
        uint32 Track
        ) {

        // Uxy command

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 CommandSlot;
        uint32 OldData;
        uint32 OldDataMask;
        uint8 * WriteSlotInfo;
        uint8 SlotsToWriteTo;
        uint32 SpecifiedData;


        // АБВллллллллллллл CODE лллллллллллллВБА


        // ллл First, we will get the old data and store the command memory ллл

        CommandSlot = ReadCMDMapBuffer[53];
        OldData = 0;

        if ( CommandSlot != 0xFF ) {

            OldData = TrackRecCom1ACS ( Track, CommandSlot );

        }

        // OldData is now the old data.  Get a bitmask of what wasn't specified

        OldDataMask = ~DataSizeMaskTable[CMDDataSize];

        if ( (CMDData.byte[0] & 240) == 0 ) {

            // First 4 bits weren't included, so copy just them
            OldDataMask |= 240;

        }

        if ( VersionEmulation == 3 ) {

            // DO THIS FOR IMPULSE TRACKER COMMAND MODE ONLY

            if ( (CMDData.byte[0] & 15) == 0 ) {

                // Last 4 bits weren't included, so copy just them
                OldDataMask |= 15;
            }
        }

        // Zero out what wasn't specified in CMDData
        CMDData.dword &= DataSizeMaskTable[CMDDataSize];
        SpecifiedData = CMDData.dword;

        // Keep what wasn't specified in OldData
        OldData &= OldDataMask;
        CMDData.dword |= OldData;

        // Now AND all write-to data records by OldDataMask and OR them
        // by SpecifiedData

        if ( VersionEmulation == 3 ) {
            WriteSlotInfo = WriteCMDMapRef [53];
        } else {
            WriteSlotInfo = WriteCMDMapRef [33];
        }

        if ( WriteSlotInfo != NULL ) {

            // Now AND all write-to data records by OldDataMask and OR them
            // by SpecifiedData

            SlotsToWriteTo = *WriteSlotInfo;

            for ( ; SlotsToWriteTo > 0 ; SlotsToWriteTo-- ) {

                WriteSlotInfo++;
                TrackRecCom1ACS ( Track, *WriteSlotInfo ) &= OldDataMask;
                TrackRecCom1ACS ( Track, *WriteSlotInfo ) |= SpecifiedData;

            }
        }

        // ллл Now pack away the data and save the command for repetition ллл

        CMDData.byte[1] = CMDDataSize;
        SaveCommand (
                Track,
                53
                );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITFVibrato
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITFVibrato (
        uint32 Track
        ) {

        // Uxy command

        GetCMDData ( Track );

        TrackRecCCm6 [ Track ] |= 64;

        ITFVibratoInit ( Track );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITFVibratoRep
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITFVibratoRep (
        uint32 MChan,
        uint32 CMDSlot
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 Track;
        uint32 WaveForm;
        sint32 WavePosition;
        uint8 VibratoShift;
        uint32 WaveIndex;
        uint32 CMDDataBackup;

        // АБВллллллллллллл CODE лллллллллллллВБА


        CMDData.dword = MChanRecCom2ACS ( MChan, CMDSlot );

        if ( CurrSpeed == TicksLeft ) {

            // Special action for the first frame!

            Track = MChanRec0 [MChan];

            if ( VersionEmulation == 3 ) {

                if ( MChanRecSmp0[MChan] == MChanRecSmp7[MChan]->PRSD ) {

                    if ( MChanRecSmp1[MChan] == 0 ) {

                        // We are at the beginning of the sample
                        TrackRecCCm1[Track] = 0;
                    }
                }
            }

            WaveForm = TrackRecCCm5[Track] & 3;

            if ( WaveForm == 3 ) {

                CB_GetRand ( &WavePosition );

                WavePosition &= 511;
                WavePosition -= 255;

            } else {

                VibratoShift = 0;

                if ( VersionEmulation == 3 ) {

                    WaveForm += 4;
                    VibratoShift = 2;

                }

                WaveIndex = TrackRecCCm1[Track] << VibratoShift;

                WavePosition = vibtab[WaveForm][WaveIndex];

            }

            WavePosition *= CMDData.byte[0] & 15;
            WavePosition >>= VibShiftTab[variablesptr->F1 & 3] + 2;

            MChanRecCom3ACS ( MChan, CMDSlot ) = WavePosition;

        } else {

            if ( (CurrSpeed - TicksLeft) % 6 ) { return; }

            // Non-Zero frames

            // store command data properly since we've made it this far

            Track = MChanRec0 [MChan];

            if ( VersionEmulation != 3 ) {

                CMDDataBackup = CMDData.dword;
                CMDDataSize = CMDData.byte[1];

                GetOldData(
                        Track,
                        53
                        );

                CMDData.dword = CMDDataBackup;

            }

            TrackRecCCm1[Track] += CMDData.byte[0] >> 4;
            TrackRecCCm1[Track] &= 63;

            WaveForm = TrackRecCCm5[Track] & 3;

            if ( WaveForm == 3 ) {

                CB_GetRand ( &WavePosition );

                WavePosition &= 511;
                WavePosition -= 255;

            } else {

                VibratoShift = 0;

                if ( VersionEmulation == 3 ) {

                    WaveForm += 4;
                    VibratoShift = 2;

                }

                WaveIndex = TrackRecCCm1[Track] << VibratoShift;

                WavePosition = vibtab[WaveForm][WaveIndex];

            }

            WavePosition *= CMDData.byte[0] & 15;
            WavePosition >>= VibShiftTab[variablesptr->F1 & 3] + 2;

            MChanRecCom3ACS ( MChan, CMDSlot ) = WavePosition;
        }
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITSlideToNoteInit
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITSlideToNoteInit (
        uint32 Track
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        union {
                uint32 dword;
                uint8 byte[4];
                uint16 word[2];
                } CommandInfo;
        sample * SamplePTR;
        uint8 DestinationNote;
        uint16 Sample;
        uint16 SampleSeek;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Get and save the original command info

        CommandInfo.dword = CMDData.dword & DataSizeMaskTable[CMDDataSize];

        if ( CMDDataSize == 4 ) {

            // Sample was specified.  Let's check its validity

            SamplePTR = CheckSample ( CMDData.word[1] - 1);

            if ( SamplePTR == NULL ) {

                // Great, sample specified does not exist.  What to do?

                // If F2 & 2 is zero, cut the note and set "last samp" to dx
                // If F2 & 2 is 2, then { try to use last sample.  If there
                //      IS no last sample, quit. }

                if ( (variablesptr->F2 & 2) == 0 ) {
                    goto ITSlideToNote_SaveLast_CutNote_Exit;
                }

                if ( (TrackRec1[Track] & 4) == 0 ) {
                    goto ITSlideToNote_SaveLast_CutNote_Exit;
                }

                SamplePTR = CheckSample ( TrackRec3[Track] );

                if ( SamplePTR == NULL ) {
                    goto ITSlideToNote_SaveLast_CutNote_Exit;
                }

            }

        } else {

            // Sample was not specified

            if ( (TrackRec1[Track] & 4) == 0 ) {
                goto ITSlideToNote_CutNote_Exit;
            }

            SamplePTR = CheckSample ( TrackRec3[Track] );

            if ( SamplePTR == NULL ) {
                goto ITSlideToNote_SaveLast_CutNote_Exit;
            }

        }

        if ( CMDDataSize >= 2 ) {

            CMDDataSize = 1;
            DestinationNote = CMDData.byte[1];

            if ( DestinationNote != 0 ) {

                DestinationNote--;

                TrackRec5 [Track] = DestinationNote;

                // Calculate TrackRecCCm7

                TrackRecCCm7 [Track] = ((uint64)PitchTable[DestinationNote] * SamplePTR->PHZ) >> 8;

            }

            if ( CMDData.byte[0] == 0 ) {
                CMDDataSize = 0;
            }

        }

        GetOldData (
                Track,
                39
                );

        // Restore all but first byte in CMDData

        CommandInfo.byte[0] = CMDData.byte[0];
        CMDData.dword = CommandInfo.dword;

        // Check if any channels are going to actually be affected by this

        if ( ChannelTree ( Track ) ) {

            // Hurray, some sounds will be affected, so play the inst as usual

            if ( CMDData.word[1] ) {

                CommandInfo.dword = CMDData.dword;
                CMDDataSize = 2;

                CMDData.word[0] = LEND_UINT16 ( CMDData.word[1] - 1 );

                SetSampInst ( Track );
                CMDData.dword = CommandInfo.dword;

            }

        } else {

            // Initialize a note at current channel volume if no sample, or at
            // sample's volume

            CommandInfo.dword = CMDData.dword;

            if ( CMDData.byte[1] ) {

                CMDNoteToAffect = CMDData.byte[1] - 1;

                Sample = CMDData.word[1] - 1;

                for (;;) {

                    if ( CMDDataSize < 4 ) {

                        if ( (TrackRec1[Track] & 4) == 0 ) {
                            break;
                        }

                        Sample = TrackRec3 [Track];
                    }

                    CMDData.byte[2] = 255;
                    CMDData.byte[0] = Sample;
                    CMDData.byte[3] = Sample >> 8;

                    // Search for sample, check if exists

                    if ( sampamount == 0 ) {
                        ReRouter (
                                Track,
                                MChanNoteCut
                                );
                        return;
                    }

                    for ( SampleSeek = 0 ; SampleSeek < sampamount ; SampleSeek++ ) {

                        if ( samplistptr[SampleSeek]->SN == Sample ) {

                            CMDData.byte[1] = samplistptr[Sample]->DV;
                            CMDDataSize = 4;
                            TrackNoteOn (
                                    Track,
                                    0
                                    );
                            break;
                        }
                    }
                    break;
                }
            }

            CMDData.dword = CommandInfo.dword;

        }

        if ( TrackRecCCm7[Track] ) {

            SaveCommand (
                    Track,
                    39
                    );

        }

        return;

ITSlideToNote_SaveLast_CutNote_Exit:

        TrackRec3[Track] = Sample;
        TrackRec1[Track] |= 4;

ITSlideToNote_CutNote_Exit:

        if ( CMDDataSize > 0 ) {

            CMDDataSize = 1;

            if ( CMDData.byte[0] == 0 ) {
                CMDDataSize = 0;
            }
        }

        GetOldData (
                Track,
                39
                );

        ReRouter (
                Track,
                MChanNoteCut
                );

        return;
}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITSlideToNote
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITSlideToNote (
        uint32 Track
        ) {
        // Gxxyyzzzz command

        GetCMDData ( Track );

        ITSlideToNoteInit ( Track );

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITSlideToNoteRep
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITSlideToNoteRep (
        uint32 MChan,
        uint32 CMDSlot
        ) {

        // Gxxyyzzzz command

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 Track;
        uint32 DestPeriod;
        uint32 OldPeriod;
        uint32 DeltaPeriod;
        uint32 SlideRate;
        uint32 HZ;

        uint32 GlissSlideRatio;      // 16.16 ratio for normalizing the note
        uint32 GlissIndex;
        uint32 LowerRatio;
        uint32 LowerDiff;
        uint32 UpperDiff;

        // АБВллллллллллллл CODE лллллллллллллВБА

        CMDData.dword = MChanRecCom2ACS ( MChan, CMDSlot );

        Track = MChanRec0[MChan];

        if ( CurrSpeed == TicksLeft ) {

            // Special action for the first frame!

            DestPeriod = 3665166336 / TrackRecCCm7[Track];
            MChanRecCom4ACS ( MChan, CMDSlot ) = DestPeriod;

        } else {

            if ( (CurrSpeed - TicksLeft) % 6 ) {
                return;
            }

            // Each frame border

            DestPeriod = MChanRecCom4ACS ( MChan, CMDSlot );

            OldPeriod = 3665166336 / MChanRecFrq2[MChan];

            if ( DestPeriod > OldPeriod ) {
                DeltaPeriod = DestPeriod - OldPeriod;
            } else {
                DeltaPeriod = OldPeriod - DestPeriod;
            }

            SlideRate = (uint32)CMDData.byte[0] << 2;

            // DestPeriod, OldPeriod, SlideRate and DeltaPeriod are ready

            if ( DeltaPeriod <= SlideRate ) {

                if ( VersionEmulation >= 3 ) {
                    TrackRecCCm7 [Track] = 0;
                }

                OldPeriod = DestPeriod;

            } else {

                if ( OldPeriod >= DestPeriod ) {
                    OldPeriod -= SlideRate;
                } else {
                    OldPeriod += SlideRate;
                }

            }

            OldPeriod = ITEmulationApplyLimit ( OldPeriod );

            if ( OldPeriod == 0 ) {
                MChanStopMixing ( MChan );
                return;
            }

            HZ = 3665166336 / OldPeriod;
            MChanRecFrq2 [MChan] = HZ;
            TrackRec7 [Track] = HZ;
            MChanRecFrq3 [MChan] = ((uint64)HZ << 8) / PlaybackHZ;

        }

        // Do glissando if it's on

        if ( (TrackRecCCm5[Track] & 64) == 0 ) {

            GlissSlideRatio = 65536;

        } else {

            // It's on!  Now convert current HZ into a ratio
            // ratio = (CurrHZ*65536) / C5SPD

            HZ = MChanRecFrq2 [MChan];

            GlissSlideRatio = ((uint64)HZ << 8) / MChanRecSmp7[MChan]->PHZ;
            LowerRatio = 0;

            // Now look in glissando table for the first value that's higher
            // than GlissSlideRatio.  If none are, make the pitch go to
            // zero (it will be auto-clipped later).

            GlissIndex = 0;

            for ( ;; ) {

                if ( GlissSlideRatio > GlissandoTable[GlissIndex] ) {

                    LowerRatio = GlissandoTable[GlissIndex];

                } else {

                    // The note was found!!!  Let's normalize this note

                    // Which is closer to GlissSlideRatio: LowerRatio or
                    //      GlissandoTable[GlissIndex] ?

                    LowerDiff = GlissSlideRatio - LowerRatio;
                    UpperDiff = GlissandoTable[GlissIndex] - GlissSlideRatio;

                    if ( LowerDiff >= UpperDiff ) {

                        // Move to GlissandoTable[GlissIndex]

                        GlissSlideRatio = ((uint64)GlissandoTable[GlissIndex] << 16) / GlissSlideRatio;

                    } else {

                        // Move to LowerRatio

                        GlissSlideRatio = ((uint64)LowerRatio << 16) / GlissSlideRatio;

                    }

                    break;

                }

                GlissIndex++;
                if ( GlissIndex == 108 ) {
                    GlissSlideRatio = 0;
                    break;
                }
            }
        }

        // Store GlissSlideRatio value into the first auxiliary dword

        MChanRecCom3ACS ( MChan, CMDSlot ) = GlissSlideRatio;

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITKxy
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITKxy (
        uint32 Track
        ) {

        // Initialize the Kxy command

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 CMDDataSizeBackup;
        uint8 CMDNoteToAffectBackup;
        uint32 CMDDataBackup;
        uint32 CMDRowsToLastBackup;
        uint16 CMDTicksToLastBackup;

        // АБВллллллллллллл CODE лллллллллллллВБА


        GetCMDData ( Track );

        CMDDataBackup = CMDData.dword;
        CMDDataSizeBackup = CMDDataSize;
        CMDRowsToLastBackup = CMDRowsToLast;
        CMDTicksToLastBackup = CMDTicksToLast;
        CMDNoteToAffectBackup = CMDNoteToAffect;

        CMDData.dword = 0;
        CMDDataSize = 0;

        if ( (TrackRecCCm6[Track] & 64) && (VersionEmulation == 3) ) {

            ITFVibratoInit ( Track );

        } else {

            ITVibratoInit ( Track );

        }

        CMDData.dword = CMDDataBackup;
        CMDDataSize = CMDDataSizeBackup;
        CMDRowsToLast = CMDRowsToLastBackup;
        CMDTicksToLast = CMDTicksToLastBackup;
        CMDNoteToAffect = CMDNoteToAffectBackup;

        GetOldData (
                Track,
                36
                );

        if ( VersionEmulation != 3 ) {

            // Disable fine slides for ST3 mode

            if ( CMDData.byte[0] & 15 ) {

                if ( CMDData.byte[0] & 240 ) {

                    if (    ( (CMDData.byte[0] & 15) == 15 ) ||
                            ( (CMDData.byte[0] & 240) == 240 )
                            ) {

                                CMDData.dword = 0;
                    }
                }
            }
        }

        ITVolSlideInit ( Track );

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITLxy
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITLxy (
        uint32 Track
        ) {

        // Initialize the Lxy command

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 CMDDataBackup;

        // АБВллллллллллллл CODE лллллллллллллВБА

        GetCMDData ( Track );

        CMDDataBackup = CMDData.dword & DataSizeMaskTable[CMDDataSize];

        CMDData.byte[0] = 0;

        if ( CMDDataSize <= 1 ) {
            CMDDataSize = 0;
        }

        ITSlideToNoteInit ( Track );

        CMDDataSize = 0;
        CMDData.dword = CMDDataBackup;

        if ( CMDData.byte[0] ) {
            CMDDataSize = 1;
        }

        GetOldData (
                Track,
                36
                );

        // JUMP TO "CALL ITVOLSLIDEFOROTHERCOMMANDS" UNDER IT COMMAND EMULATION

        if ( CMDData.byte[0] != 0xFF ) {

            if (    ( (CMDData.byte[0] & 15) == 15 ) ||
                    ( (CMDData.byte[0] & 240) == 240 )
                    ) {

                        CMDData.byte[0] = 0;

            }

        }

        ITVolSlideInit ( Track );

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITTremor
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITTremor (
        uint32 Track
        ) {

        // The irritating tremor command Ixy

        GetCMDData ( Track );

        GetOldData (
                Track,
                41
                );

        CMDData.byte[1] = CMDPrefix;
        CMDData.word[1] = Track;

        SaveGCommand ( 41 );

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITTremorRep_onST3      ( used by:  ITTremorRep )
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITTremorRep_onST3 (
        uint32 MChan
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 Volume;

        // АБВллллллллллллл CODE лллллллллллллВБА

        Volume = TrackRecCCm11 [ MChanRec0[MChan] ];
        MChanRecVol4 [MChan] = Volume;
        MChanRecVol1 [MChan] = ( (uint16)VolumeFactor.Current * Volume ) >> 7;

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITTremorRep_offST3     ( used by:  ITTremorRep )
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITTremorRep_offST3 (
        uint32 MChan
        ) {


        MChanRecVol1 [MChan] = 0;
        MChanRecVol4 [MChan] = 0;

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITTremorRep
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITTremorRep (
        uint32 MChan,
        uint32 CMDSlot
        ) {

        // The irritating tremor command Ixy

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 Track;

        // АБВллллллллллллл CODE лллллллллллллВБА

        CMDData.dword = GCommands2 [CMDSlot];

        CMDPrefix = CMDData.byte[1];
        Track = CMDData.word[1];

        if ( (CurrSpeed - TicksLeft) % 6 ) {
            return;
        }

        // Frame code

        if ( VersionEmulation == 3 ) {

            // Impulse tracker tremor!

            TrackRecCCm3[Track] &= ~32;
            TrackRecCCm3[Track] |= (TrackRecCCm3[Track] & 16) << 1;

            if ( TrackRecCCm3[Track] & 15 ) {
                TrackRecCCm3[Track]--;
                return;
            }

            TrackRecCCm3[Track] ^= 16+32;

            if ( TrackRecCCm3[Track] ) {

                TrackRecCCm3[Track] |= CMDData.byte[0] >> 4;

            } else {

                TrackRecCCm3[Track] |= CMDData.byte[0] & 15;

            }

        } else {

            // ST3 tremor!

            if ( TrackRecCCm3[Track] & 15 ) {

                TrackRecCCm3[Track]--;
                return;

            }

            TrackRecCCm3[Track] &= 31;
            TrackRecCCm3[Track] ^= 16;

            if ( TrackRecCCm3[Track] ) {

                TrackRecCCm3[Track] |= 32;
                TrackRecCCm3[Track] |= CMDData.byte[0] >> 4;
                ReRouter (
                        Track,
                        ITTremorRep_onST3
                        );

            } else {

                TrackRecCCm3[Track] |= 32;
                TrackRecCCm3[Track] |= CMDData.byte[0] & 15;
                ReRouter (
                        Track,
                        ITTremorRep_offST3
                        );

            }
        }

        return;

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITArpeggio
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITArpeggio (
        uint32 Track
        ) {

        // The INCREDIBLY irritating arpeggio command Jxy

        GetCMDData ( Track );

        GetOldData (
                Track,
                42
                );

        SaveCommand (
                Track,
                42
                );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITArpeggioRep
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITArpeggioRep (
        uint32 MChan,
        uint32 CMDSlot
        ) {

        // The INCREDIBLY irritating arpeggio command Jxy

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 ActionType;
        uint32 HalfSteps;

        // АБВллллллллллллл CODE лллллллллллллВБА

        CMDData.dword = MChanRecCom2ACS ( MChan, CMDSlot );

        if ( (CurrSpeed - TicksLeft) % 6 ) {
            return;
        }

        // Frame code

        ActionType = ((CurrSpeed - TicksLeft) / 6) % 3;

        // if ActionType = 0 then bump up zero halfsteps
        // if ActionType = 1 then bump up CMDData SHR 4 halfsteps
        // if ActionType = 2 then bump up CMDData AND 15 halfsteps

        if ( ActionType == 1 ) {

            HalfSteps = PitchTable [ (CMDData.byte[0] >> 4) + 60 ];
            MChanRecCom3ACS ( MChan, CMDSlot ) = HalfSteps;

            return;
        }

        if ( ActionType == 2 ) {

            HalfSteps = PitchTable [ (CMDData.byte[0] & 15) + 60 ];
            MChanRecCom3ACS ( MChan, CMDSlot ) = HalfSteps;

            return;
        }

        MChanRecCom3ACS ( MChan, CMDSlot ) = 0x10000;

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITRetrigger
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITRetrigger (
        uint32 Track
        ) {

        // Retrigger Qxy command

        GetCMDData ( Track );

        GetOldData (
                Track,
                49
                );

        CMDData.byte[1] = CMDPrefix;
        CMDData.word[1] = Track;

        SaveGCommand ( 49 );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITRetriggerRep_FixHZ       ( used by:  ITRetriggerRep )
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


void ITTriggerRep_FixHZ (
        uint32 MChan
        ) {

        TrackRec7 [ MChanRec0[MChan] ] = FixHZ;

        MChanRecFrq2 [MChan] = FixHZ;
        MChanRecFrq3 [MChan] = ((uint64)FixHZ << 8) / PlaybackHZ;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITRetriggerRep
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITRetriggerRep (
        uint32 MChan,
        uint32 CMDSlot
        ) {

        // Retrigger Qxy command

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 Track;
        uint16 Volume;
        uint8 TickDelay;

        // АБВллллллллллллл CODE лллллллллллллВБА

        CMDData.dword = GCommands2[CMDSlot];

        CMDPrefix = CMDData.byte[1];
        Track = CMDData.word[1];

        if ( (CurrSpeed - TicksLeft) % 6 ) {
            return;
        }

        // Frame code

        if ( VersionEmulation == 3 ) {
            if ( (CMDData.byte[0] & 15) == 0 ) {
                CMDData.byte[0]++;
            }
        }

        if ( (CMDData.byte[0] & 15) == 0 ) {
            return;
        }

        if ( TrackRecCCm4[Track] & 240 ) {

            TrackRecCCm4[Track] -= 16;
            return;

        }

        TickDelay = ( CMDData.byte[0] - 1 ) & 15;

        if (    ( VersionEmulation != 3 ) ||
                ( ChannelTree (Track) )
                ) {

                    Volume = TrackRec6 [Track];

                    switch ( CMDData.byte[0] >> 4 ) {

                        case 1:

                            Volume -= 2;
                            Volume &= (uint16)~Volume >> 8;
                            break;

                        case 2:

                            Volume -= 4;
                            Volume &= (uint16)~Volume >> 8;
                            break;

                        case 3:

                            Volume -= 8;
                            Volume &= (uint16)~Volume >> 8;
                            break;

                        case 4:

                            Volume -= 16;
                            Volume &= (uint16)~Volume >> 8;
                            break;

                        case 5:

                            Volume -= 32;
                            Volume &= (uint16)~Volume >> 8;
                            break;

                        case 6:

                            Volume = (Volume * 2) / 3;
                            break;

                        case 7:

                            Volume >>= 1;
                            break;

                        case 9:

                            Volume += 2;
                            if ( Volume <= 128 ) { break; }
                            Volume = 128;
                            break;

                        case 10:

                            Volume += 4;
                            if ( Volume <= 128 ) { break; }
                            Volume = 128;
                            break;


                        case 11:

                            Volume += 8;
                            if ( Volume <= 128 ) { break; }
                            Volume = 128;
                            break;


                        case 12:

                            Volume += 16;
                            if ( Volume <= 128 ) { break; }
                            Volume = 128;
                            break;


                        case 13:

                            Volume += 32;
                            if ( Volume <= 128 ) { break; }
                            Volume = 128;
                            break;

                        case 14:

                            Volume = (Volume * 3) / 2;
                            if ( Volume <= 128 ) { break; }
                            Volume = 128;
                            break;

                        case 15:

                            Volume <<= 1;
                            if ( Volume <= 128 ) { break; }
                            Volume = 128;
                            break;

                        default:

                            break;

                    }

                    CMDData.byte[1] = Volume;
                    CMDData.byte[2] = 255;
                    CMDData.byte[0] = TrackRec3[Track];
                    CMDData.byte[3] = TrackRec3[Track] >> 8;
                    CMDDataSize = 4;
                    CMDNoteToAffect = TrackRec5[Track];
                    FixHZ = TrackRec7[Track];

                    TrackNoteOn (
                            Track,
                            0
                            );

                    ReRouter (
                            Track,
                            ITTriggerRep_FixHZ
                            );

        }

        TrackRecCCm4[Track] |= TickDelay << 4;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITTremolo
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITTremolo (
        uint32 Track
        ) {

        // Rxy command

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 CommandSlot;
        uint32 OldData;
        uint32 OldDataMask;
        uint8 * WriteSlotInfo;
        uint8 SlotsToWriteTo;
        uint32 SpecifiedData;

        // АБВллллллллллллл CODE лллллллллллллВБА


        // ллл First, we will get the data from the instruction ллл

        GetCMDData ( Track );


        // ллл Next, we will get the old data and store the command memory ллл

        CommandSlot = ReadCMDMapBuffer[50];
        OldData = 0;

        if ( CommandSlot != 0xFF ) {

            OldData = TrackRecCom1ACS ( Track, CommandSlot );

        }

        // OldData is now the old data.  Get a bitmask of what wasn't specified

        OldDataMask = ~DataSizeMaskTable[CMDDataSize];

        if ( (CMDData.byte[0] & 240) == 0 ) {

            // First 4 bits weren't included, so copy just them
            OldDataMask |= 240;

        }

        if ( VersionEmulation == 3 ) {

            // DO THIS FOR IMPULSE TRACKER COMMAND MODE ONLY

            if ( (CMDData.byte[0] & 15) == 0 ) {

                // Last 4 bits weren't included, so copy just them
                OldDataMask |= 15;
            }
        }

        // Zero out what wasn't specified in CMDData
        CMDData.dword &= DataSizeMaskTable[CMDDataSize];
        SpecifiedData = CMDData.dword;

        // Keep what wasn't specified in OldData
        OldData &= OldDataMask;
        CMDData.dword |= OldData;

        // Now AND all write-to data records by OldDataMask and OR them
        // by SpecifiedData

        WriteSlotInfo = WriteCMDMapRef [50];

        if ( WriteSlotInfo != NULL ) {

            // Now AND all write-to data records by OldDataMask and OR them
            // by SpecifiedData

            SlotsToWriteTo = *WriteSlotInfo;

            for ( ; SlotsToWriteTo > 0 ; SlotsToWriteTo-- ) {

                WriteSlotInfo++;
                TrackRecCom1ACS ( Track, *WriteSlotInfo ) &= OldDataMask;
                TrackRecCom1ACS ( Track, *WriteSlotInfo ) |= SpecifiedData;

            }
        }

        // ллл Now pack away the data and save the command for repetition ллл

        SaveCommand (
                Track,
                50
                );

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITTremoloRep
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITTremoloRep (
        uint32 MChan,
        uint32 CMDSlot
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 Track;
        uint32 WaveForm;
        sint32 WavePosition;
        uint8 VibratoShift;
        uint32 WaveIndex;

        // АБВллллллллллллл CODE лллллллллллллВБА


        CMDData.dword = MChanRecCom2ACS ( MChan, CMDSlot );

        if ( CurrSpeed == TicksLeft ) {

            // Special action for the first frame!

            Track = MChanRec0 [MChan];

            WaveForm = ( TrackRecCCm5[Track] >> 2 ) & 3;

            if ( WaveForm == 3 ) {

                CB_GetRand ( &WavePosition );

                WavePosition &= 511;
                WavePosition -= 255;

            } else {

                VibratoShift = 0;

                if ( VersionEmulation == 3 ) {

                    WaveForm += 4;
                    VibratoShift = 2;

                }

                WaveIndex = TrackRecCCm2[Track] << VibratoShift;

                WavePosition = vibtab[WaveForm][WaveIndex];

            }

            WavePosition *= CMDData.byte[0] & 15;
            WavePosition >>= 6;

            if ( VersionEmulation == 3 ) {

                // FOR IMPULSE TRACKER MODE

                MChanRecCom3ACS ( MChan, CMDSlot ) = WavePosition;

            } else {

                // FOR SCREAM TRACKER MODE

                TrackRecCCm8[Track] = WavePosition;

            }

        } else {

            if ( (CurrSpeed - TicksLeft) % 6 ) { return; }

            // Non-Zero frames

            Track = MChanRec0 [MChan];

            TrackRecCCm2[Track] += CMDData.byte[0] >> 4;
            TrackRecCCm2[Track] &= 63;

            WaveForm = ( TrackRecCCm5[Track] >> 2 ) & 3;

            if ( WaveForm == 3 ) {

                CB_GetRand ( &WavePosition );

                WavePosition &= 511;
                WavePosition -= 255;

            } else {

                VibratoShift = 0;

                if ( VersionEmulation == 3 ) {

                    WaveForm += 4;
                    VibratoShift = 2;

                }

                WaveIndex = TrackRecCCm2[Track] << VibratoShift;

                WavePosition = vibtab[WaveForm][WaveIndex];

            }

            WavePosition *= CMDData.byte[0] & 15;
            WavePosition >>= 6;

            if ( VersionEmulation == 3 ) {

                // IMPULSE TRACKER

                // Set local change to offset
                MChanRecCom3ACS ( MChan, CMDSlot ) = WavePosition;

                // Set permanent change to zero
                TrackRecCCm8 [Track] = 0;

            } else {

                // SCREAM TRACKER

                // Set permanent change to offset
                TrackRecCCm8 [Track] = WavePosition;

                // Set local change to zero
                MChanRecCom3ACS ( MChan, CMDSlot ) = 0;
            }
        }

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITNewGlobalVolume
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITNewGlobalVolume (
        uint32 Track
        ) {

        // Sets volume factor for ST3 emulation, and global volume for IT

        GetCMDData ( Track );

        GetOldData (
                Track,
                54
                );

        if ( VersionEmulation != 3 ) {

            if ( CMDData.byte[0] <= 0x40 ) {

                VolumeFactor.NextFrame = CMDData.byte[0] * 2;

            }

        } else {

            if ( CMDData.byte[0] <= 0x80 ) {

                CurrGlobalVolume = CMDData.byte[0];

            }
        }

}

//ФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФ
//               IMPULSE TRACKER ONLY COMMANDS



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITPanbrello
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITPanbrello (
        uint32 Track
        ) {

        // Yxy command

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 CommandSlot;
        uint32 OldData;
        uint32 OldDataMask;
        uint8 * WriteSlotInfo;
        uint8 SlotsToWriteTo;
        uint32 SpecifiedData;

        // АБВллллллллллллл CODE лллллллллллллВБА


        // ллл First, we will get the data from the instruction ллл

        GetCMDData ( Track );


        // ллл Next, we will get the old data and store the command memory ллл

        if ( VersionEmulation != 3 ) {

            GetOldData (
                    Track,
                    57
                    );
            return;
        }

        CommandSlot = ReadCMDMapBuffer[57];
        OldData = 0;

        if ( CommandSlot != 0xFF ) {

            OldData = TrackRecCom1ACS ( Track, CommandSlot );

        }

        // OldData is now the old data.  Get a bitmask of what wasn't specified

        OldDataMask = ~DataSizeMaskTable[CMDDataSize];

        if ( (CMDData.byte[0] & 240) == 0 ) {

            // First 4 bits weren't included, so copy just them
            OldDataMask |= 240;

        }

        if ( (CMDData.byte[0] & 15) == 0 ) {

            // Last 4 bits weren't included, so copy just them
            OldDataMask |= 15;
        }

        // Zero out what wasn't specified in CMDData
        CMDData.dword &= DataSizeMaskTable[CMDDataSize];
        SpecifiedData = CMDData.dword;

        // Keep what wasn't specified in OldData
        OldData &= OldDataMask;
        CMDData.dword |= OldData;

        // Now AND all write-to data records by OldDataMask and OR them
        // by SpecifiedData

        WriteSlotInfo = WriteCMDMapRef [57];

        if ( WriteSlotInfo != NULL ) {

            // Now AND all write-to data records by OldDataMask and OR them
            // by SpecifiedData

            SlotsToWriteTo = *WriteSlotInfo;

            for ( ; SlotsToWriteTo > 0 ; SlotsToWriteTo-- ) {

                WriteSlotInfo++;
                TrackRecCom1ACS ( Track, *WriteSlotInfo ) &= OldDataMask;
                TrackRecCom1ACS ( Track, *WriteSlotInfo ) |= SpecifiedData;

            }
        }

        // ллл Now pack away the data and save the command for repetition ллл

        SaveCommand (
                Track,
                57
                );

}




// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITPanbrelloRep
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITPanbrelloRep (
        uint32 MChan,
        uint32 CMDSlot
        ) {

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint32 Track;
        uint32 WaveForm;
        sint32 WavePosition;
        uint32 WaveIndex;

        // АБВллллллллллллл CODE лллллллллллллВБА


        CMDData.dword = MChanRecCom2ACS ( MChan, CMDSlot );


        if ( (CurrSpeed - TicksLeft) % 6 ) { return; }

        // All Frames

        Track = MChanRec0 [MChan];

        TrackRecCCm10[Track] += CMDData.byte[0] >> 4;

        WaveForm = ( TrackRecCCm5[Track] >> 4 ) & 3;

        if ( WaveForm == 3 ) {

            // If counter is zero, set it to left operand and get random value

            if ( TrackRecCCm6[Track] & 240 ) {
                TrackRecCCm6[Track] -= 16;
                return;

            }

            TrackRecCCm6[Track] |= CMDData.byte[0] & 240;

            if ( CMDData.byte[0] & 240 ) {
                TrackRecCCm6[Track] -= 16;
            }

            CB_GetRand ( &WavePosition );

            WavePosition &= 511;
            WavePosition -= 255;

        } else {

            WaveForm += 4;

            WaveIndex = TrackRecCCm10[Track];
            WavePosition = vibtab[WaveForm][WaveIndex];

        }

        WavePosition *= CMDData.byte[0] & 15;
        WavePosition >>= 6;

        TrackRecCCm9 [Track] = WavePosition;

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITSetTrackVol
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITSetTrackVol (
        uint32 Track
        ) {

        // Mxx command

        GetCMDData ( Track );

        GetOldData (
                Track,
                45
                );

        if ( VersionEmulation == 3 ) {

            if ( CMDData.byte[0] <= 0x40 ) {

                TrackRec0[Track] = CMDData.byte[0] * 2;
            }
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITTrackVolSlide
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITTrackVolSlide (
        uint32 Track
        ) {

        // Volume slide Nxy command

        GetCMDData ( Track );

        GetOldData (
                Track,
                46
                );

        if ( VersionEmulation == 3 ) {

            CMDData.byte[1] = CMDPrefix;
            CMDData.word[1] = Track;
            CMDDataSize = 4;

            SaveGCommand ( 46 );

        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITTrackVolSlideMain          ( used by:  ITTrackVolSlideRep )
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITTrackVolSlideMain (
        uint32 Track
        ) {

        // Main volume sliding routine

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint16 Volume;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( (CMDData.byte[0] & 15) == 15 ) {

            if ( CMDData.byte[0] & 240 ) {

                return;
            }
        }

        if ( (CMDData.byte[0] >> 4) == 15 ) {

            if ( CMDData.byte[0] & 15 ) {

                return;
            }
        }

        if ( (CMDData.byte[0] & 15) == 0 ) {

            Volume = TrackRec0[Track] + ( CMDData.byte[0] >> 4 ) * 2;

            if ( Volume >= 128 ) {
                Volume = 128;
            }

            TrackRec0[Track] = Volume;

        }

        if ( (CMDData.byte[0] >> 4) == 0 ) {


            Volume = TrackRec0[Track] - ( CMDData.byte[0] & 15 ) * 2;

            Volume &= (uint16)~Volume >> 8;

            TrackRec0[Track] = Volume;

        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITTrackVolSlideRep
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITTrackVolSlideRep (
        uint32 MChan,
        uint32 CMDSlot
        ) {

        // Volume slide for track's volume called each tick

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint16 Volume;
        uint32 Track;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Unpack command data from the extra data storage area

        CMDData.dword = GCommands2 [CMDSlot];

        CMDPrefix = CMDData.byte[1];
        Track = CMDData.word[1];


        // Process the volume slide

        if ( CurrSpeed == TicksLeft ) {

            // Special action for the first frame!

            if ( (CMDData.byte[0] & 15) == 15 ) {

                // This is either a fine slide up or 0F
                if ( CMDData.byte[0] & 240 ) {

                    // This is definitely a fine slide up

                    Volume = TrackRec0[Track] + (CMDData.byte[0] >> 4) * 2;

                    if ( Volume >= 128 ) {
                        Volume = 128;
                    }

                    TrackRec0 [Track] = Volume;

                    return;
                }
            }

            if ( (CMDData.byte[0] >> 4) == 15 ) {

                // This is either a fine slide down or an F0
                if ( CMDData.byte[0] & 15 ) {

                    // This is definitely a fine slide down

                    Volume = TrackRec0[Track] - (CMDData.byte[0] & 15) * 2;

                    Volume &= (uint16)~Volume >> 8;

                    TrackRec0 [Track] = Volume;

                    return;

                }
            }

            // It was not a fine slide.

            // Do a normal volume slide frame if the flag says to do it.

            if ( (variablesptr->F2 & 8) == 0 ) {
                ITTrackVolSlideMain ( Track );
            }

        } else {

            // Call main IT volume slide command if on a frame border

            if ( (CurrSpeed - TicksLeft) % 6 ) {
                return;
            }

            ITTrackVolSlideMain ( Track );

        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITTrackPanSlide
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITTrackPanSlide (
        uint32 Track
        ) {

        // Pan slide Pxy command

        GetCMDData ( Track );

        GetOldData (
                Track,
                48
                );

        CMDData.byte[1] = CMDPrefix;
        CMDData.word[1] = Track;
        CMDDataSize = 4;

        SaveGCommand ( 48 );

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITTrackPanSlideMainMC      ( used by:  ITTrackPanSlideRepMC )
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITTrackPanSlideMainMC (
        uint32 MChan
        ) {

        // Main pan sliding routine

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint16 Pan;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( (CMDData.byte[0] & 15) == 15 ) {

            if ( CMDData.byte[0] & 240 ) {

                return;
            }
        }

        if ( (CMDData.byte[0] >> 4) == 15 ) {

            if ( CMDData.byte[0] & 15 ) {

                return;
            }
        }

        if ( (CMDData.byte[0] & 15) == 0 ) {

            Pan = MChanRecPan1[MChan] - ( CMDData.byte[0] >> 4 ) * 2;

            Pan &= (uint16)~Pan >> 8;

            MChanRecPan1[MChan] = Pan;

        }

        if ( (CMDData.byte[0] >> 4) == 0 ) {


            Pan = MChanRecPan1[MChan] + ( CMDData.byte[0] & 15 ) * 2;

            if ( Pan >= 128 ) {
                Pan = 128;
            }

            MChanRecPan1[MChan] = Pan;

        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITTrackPanSlideRepMC       ( used by:  ITTrackPanSlideRep )
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITTrackPanSlideRepMC (
        uint32 MChan
        ) {

        // Pan slide called each tick

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint16 Pan;

        // АБВллллллллллллл CODE лллллллллллллВБА


        if ( CurrSpeed == TicksLeft ) {

            // Special action for the first frame!

            if ( (CMDData.byte[0] & 15) == 15 ) {

                if ( CMDData.byte[0] & 240 ) {

                    // Fine slide left

                    Pan = MChanRecPan1[MChan] - ( CMDData.byte[0] >> 4 ) * 2;

                    Pan &= (uint16)~Pan >> 8;

                    MChanRecPan1 [MChan] = Pan;

                    return;
                }
            }

            if ( (CMDData.byte[0] >> 4) == 15 ) {

                if ( CMDData.byte[0] & 15 ) {

                    // Fine slide right

                    Pan = MChanRecPan1[MChan] + ( CMDData.byte[0] & 15 ) * 2;

                    if ( Pan > 128 ) {
                        Pan = 128;
                    }

                    MChanRecPan1 [MChan] = Pan;

                    return;
                }
            }

            // Do a normal pan slide frame if the flag says to do it.

            if ( (variablesptr->F2 & 8) == 0 ) {
                ITTrackPanSlideMainMC ( MChan );
            }

        } else {

            // If on a frame border, call ITTrackPanSlideMainMC

            if ( (CurrSpeed - TicksLeft) % 6 ) {
                return;
            }

            ITTrackPanSlideMainMC ( MChan );

        }

}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITTrackPanSlideMain    ( used by:  ITTrackPanSlideRep )
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITTrackPanSlideMain (
        uint32 Track
        ) {

        // Main pan sliding routine

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint16 Pan;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( (CMDData.byte[0] & 15) == 15 ) {

            if ( CMDData.byte[0] & 240 ) {

                return;
            }
        }


        if ( (CMDData.byte[0] >> 4) == 15 ) {

            if ( CMDData.byte[0] & 15 ) {

                return;
            }
        }

        if ( (CMDData.byte[0] & 15) == 0 ) {

            Pan = TrackRec4[Track] - ( CMDData.byte[0] >> 4 ) * 2;

            Pan &= (uint16)~Pan >> 8;

            TrackRec4[Track] = Pan;

            return;

        }

        if ( (CMDData.byte[0] >> 4) == 0 ) {

            Pan = TrackRec4[Track] + ( CMDData.byte[0] & 15 ) * 2;

            if ( Pan > 128 ) {
                Pan = 128;
            }

            TrackRec4[Track] = Pan;

            return;

        }
}



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITTrackPanSlideRep
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITTrackPanSlideRep (
        uint32 MChan,
        uint32 CMDSlot
        ) {

        // Panning slide for track's panning called each tick

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint16 Pan;
        uint32 Track;

        // АБВллллллллллллл CODE лллллллллллллВБА

        // Unpack command data from the extra data storage area

        CMDData.dword = GCommands2 [CMDSlot];

        CMDPrefix = CMDData.byte[1];
        Track = CMDData.word[1];


        // Process the pan slide

        if ( CurrSpeed == TicksLeft ) {

            // Special action for the first frame!

            if ( (CMDData.byte[0] & 15) == 15 ) {

                // This is either a fine slide left or 0F
                if ( CMDData.byte[0] & 240 ) {

                    // This is definitely a fine slide left

                    Pan = TrackRec4[Track] - (CMDData.byte[0] >> 4) * 2;

                    Pan &= (uint16)~Pan >> 8;

                    TrackRec4 [Track] = Pan;

                    ReRouter (
                            Track,
                            ITTrackPanSlideRepMC
                            );

                    return;
                }
            }

            if ( (CMDData.byte[0] >> 4) == 15 ) {

                // This is either a fine slide right or an F0
                if ( CMDData.byte[0] & 15 ) {

                    // This is definitely a fine slide right

                    Pan = TrackRec4[Track] + ( CMDData.byte[0] & 15 ) * 2;

                    if ( Pan > 128 ) {
                        Pan = 128;
                    }

                    TrackRec4[Track] = Pan;

                    ReRouter (
                            Track,
                            ITTrackPanSlideRepMC
                            );

                    return;

                }
            }

            // It was not a fine slide.

            // Do a normal volume slide frame if the flag says to do it.

            if ( (variablesptr->F2 & 8) == 0 ) {
                ITTrackPanSlideMain ( Track );
            }

        } else {

            // Call main IT pan slide command if on a frame border

            if ( (CurrSpeed - TicksLeft) % 6 ) {
                return;
            }

            ITTrackPanSlideMain ( Track );

        }

        ReRouter (
                Track,
                ITTrackPanSlideRepMC
                );

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITGlobalVolSlide
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITGlobalVolSlide (
        uint32 Track
        ) {

        // Global volume slide Wxy command

        GetCMDData ( Track );

        GetOldData (
                Track,
                55
                );

        if ( VersionEmulation == 3 ) {

            SaveGCommand ( 55 );

        }

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITGlobalVolSlideMain       ( used by:  ITGlobalVolSlideRep )
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITGlobalVolSlideMain () {

        // Main volume sliding routine

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint16 Volume;

        // АБВллллллллллллл CODE лллллллллллллВБА


        if ( (CMDData.byte[0] & 15) == 15 ) {

            if ( CMDData.byte[0] & 240 ) {

                return;
            }
        }

        if ( (CMDData.byte[0] >> 4) == 15 ) {

            if ( CMDData.byte[0] & 15 ) {

                return;
            }
        }

        if ( (CMDData.byte[0] & 15) == 0 ) {

            // Volume slide up

            CurrGlobalVolume += CMDData.byte[0] >> 4;

            if ( CurrGlobalVolume >= 128 ) {
                CurrGlobalVolume = 128;
            }

            return;
        }

        if ( (CMDData.byte[0] >> 4) == 0 ) {

            // Volume slide down

            Volume = CurrGlobalVolume - ( CMDData.byte[0] & 15 );

            Volume &= (uint16)~Volume >> 8;

            CurrGlobalVolume = Volume;

            return;
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITGlobalVolSlideRep
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITGlobalVolSlideRep (
        uint32 MChan,
        uint32 CMDSlot
        ) {

        // Global Volume slide called each tick

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint16 Volume;

        // АБВллллллллллллл CODE лллллллллллллВБА


        CMDData.dword = GCommands2[CMDSlot];

        if ( CurrSpeed == TicksLeft ) {

            // Special action for the first frame!

            if ( (CMDData.byte[0] & 15) == 15 ) {

                if ( CMDData.byte[0] & 240 ) {

                    // Volume slide up

                    Volume = CurrGlobalVolume + ( CMDData.byte[0] >> 4 );

                    if ( Volume >= 128 ) {
                        Volume = 128;
                    }

                    CurrGlobalVolume = Volume;

                    return;
                }
            }

            if ( (CMDData.byte[0] >> 4) == 15 ) {

                if ( CMDData.byte[0] & 15 ) {

                    // Volume slide down

                    Volume = CurrGlobalVolume - ( CMDData.byte[0] & 15 );

                    Volume &= (uint16)~Volume >> 8;

                    CurrGlobalVolume = Volume;

                    return;
                }
            }

            // Do a normal volume slide frame if the flag says to do it.

            if ( (variablesptr->F2 & 8) == 0 ) {

                ITGlobalVolSlideMain ();

            }

            return;

        } else {

            if ( (CurrSpeed - TicksLeft) % 6 ) {

                return;

            }

            ITGlobalVolSlideMain ();

        }
}



//ФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФФ
//               THE SXY BUNCH


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITSpecial
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITSpecial (
        uint32 Track
        ) {

        // Initialize the special command Sxy

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 WaveForm;

        // АБВллллллллллллл CODE лллллллллллллВБА

        GetCMDData ( Track );

        GetOldData (
                Track,
                51
                );

        SaveCommand (
                Track,
                51
                );

        switch ( CMDData.byte[0] >> 4 ) {

            case 1:     // Glissando

                if ( VersionEmulation == 2 ) {

                    if ( CMDData.byte[0] & 15 ) {
                        TrackRecCCm5[Track] |= 64;
                    } else {
                        TrackRecCCm5[Track] &= ~64;
                    }
                }

                break;

            case 3:     // New vibrato waveform

                WaveForm = CMDData.byte[0];

                if ( VersionEmulation == 3 ) {

                    // DO THE FOLLOWING FOR IT EMULATION ONLY

                    WaveForm &= 15;
                    if ( WaveForm > 3 ) { break; }

                }

                WaveForm &= 3;
                TrackRecCCm5[Track] &= ~3;
                TrackRecCCm5[Track] |= WaveForm;

                if ( VersionEmulation != 3 ) {

                    // DO THE FOLLOWING FOR ST3 EMULATION ONLY

                    if ( (CMDData.byte[0] & 4) == 0 ) {
                        TrackRecCCm1[Track] = 0;
                    }
                }

                break;

            case 4:     // New tremolo waveform

                WaveForm = CMDData.byte[0];

                if ( VersionEmulation == 3 ) {

                    // DO THE FOLLOWING FOR IT EMULATION ONLY

                    WaveForm &= 15;
                    if ( WaveForm > 3 ) { break; }

                }

                WaveForm &= 3;
                TrackRecCCm5[Track] &= ~(3 << 2);
                TrackRecCCm5[Track] |= WaveForm << 2;

                if ( VersionEmulation != 3 ) {

                    // DO THE FOLLOWING FOR ST3 EMULATION ONLY

                    if ( (CMDData.byte[0] & 4) == 0 ) {
                        TrackRecCCm2[Track] = 0;
                    }
                }

                break;

            case 5:     // New panbrello waveform

                WaveForm = CMDData.byte[0];

                WaveForm &= 15;
                if ( WaveForm > 3 ) { break; }

                WaveForm &= 3;
                TrackRecCCm5[Track] &= ~(3 << 4);
                TrackRecCCm5[Track] |= WaveForm << 4;

                break;

            case 6:     // Tick delay

                if ( VersionEmulation != 3 ) { break; }

                TicksLeft += ( CMDData.byte[0] & 15 ) * 6;

                break;

            case 8:     // Set panning

                TrackRec4[Track] = ( CMDData.byte[0] & 15 ) << 3;

                break;

            case 10:    // Stereo Control or upper Oxx set

                if ( VersionEmulation != 3 ) {

                    // This is the stereo control which I currently don't have
                    // an SBPro to determine how it works, booooooooooooo

                } else {

                    // The lower 4 bits is the new upper 4 bits for Oxx

                    TrackRecCCm4[Track] &= ~15;
                    TrackRecCCm4[Track] |= CMDData.byte[0] & 15;

                }

                break;

            case 11:    // Pattern loop

                if ( VersionEmulation == 1 ) {

                    // DO THIS OR ST3.1 EMULATION

                    if ( LoopBeginRow == 0xFFFFFFFF ) {

                        LoopBeginRow = CurrRow;
                    }
                }

                if (    ( VersionEmulation == 2 ) ||
                        ( VersionEmulation == 1 )
                        ) {

                            if ( (CMDData.byte[0] & 15) == 0 ) {
                                LoopBeginRow = CurrRow;
                                LoopIRDetect = 0;
                                break;
                            }

                            if ( VersionEmulation == 1 ) {
                                // DO THIS OR ST3.1 EMULATION

                                if ( LoopIRDetect == 1 ) {
                                    DemandLoopAction = TRUE;
                                }
                            }

                            LoopIRDetect = 1;

                            if ( LoopBackTimes == 1 ) {

                                if ( VersionEmulation == 2 ) {
                                    if ( CurrRow >= 63 ) {
                                        LoopBeginRow = 0;
                                    }
                                }

                                LoopBackTimes = 0;
                                break;
                            }

                            if ( LoopBackTimes == 0 ) {
                                LoopBackTimes = CMDData.byte[0] & 15;
                                LoopBackFlag = 1;
                                break;
                            }

                            if ( LoopBackTimes != 0 ) {
                                LoopBackTimes--;
                            }

                            if ( LoopBackTimes != 0 ) {
                                LoopBackFlag = 1;
                            }
                }

                if ( VersionEmulation == 3 ) {

                    // DO THIS FOR IMPULSE TRACKER EMULATION

                    if ( (CMDData.byte[0] & 15) == 0 ) {

                        TrackRecLoop1[Track] = CurrRow;
                        break;
                    }

                    if ( TrackRecLoop2[Track] == 1 ) {

                        TrackRecLoop2 [Track] = 0;

                        if ( CurrRow >= 63 ) {

                            TrackRecLoop1[Track] = 0;

                        } else {

                            TrackRecLoop1[Track] = CurrRow + 1;

                        }

                        break;

                    }

                    if ( TrackRecLoop2[Track] == 0 ) {

                        TrackRecLoop2[Track] = (CMDData.byte[0] & 15) + 1;
                    }

                    if ( TrackRecLoop2[Track] != 0 ) {

                        TrackRecLoop2[Track]--;

                    }

                    if ( TrackRecLoop2[Track] != 0 ) {

                        TrackRec1[Track] |= 8;
                        LoopBackFlag = 1;

                    }
                }

                break;

            case 14:        // Row Delay

                if ( VersionEmulation == 3 ) {

                    // In IT, if RowDelay is something, don't touch it
                    if ( RowDelay.Left != 0 ) { break; }

                }

                RowDelay.Left = CMDData.byte[0] & 15;
                RowDelay.Init = CMDData.byte[0] & 15;

            default:

                break;

        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITSpecialRep
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITSpecialRep (
        uint32 MChan,
        uint32 CMDSlot
        ) {

        // Repetition of the special command Sxy

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 NoteCutFrames;

        // АБВллллллллллллл CODE лллллллллллллВБА

        CMDData.dword = MChanRecCom2ACS ( MChan, CMDSlot );

        if ( CurrSpeed == TicksLeft ) {

            // Special action for the first frame!

            switch ( CMDData.byte[0] >> 4 ) {

                case 8:     // Panning set

                    MChanRecPan1 [MChan] = ( CMDData.byte[0] & 15 ) << 3;

            }

        } else {

            if ( (CurrSpeed - TicksLeft) % 6 ) { return; }

            // Non-Zero frames

            switch ( CMDData.byte[0] >> 4 ) {

                case 12:    // Note Cut

                    // If (CurrSpeed - TicksLeft)/6 = CMDData AND 15, cut note

                    NoteCutFrames = CMDData.byte[0] & 15;

                    if ( NoteCutFrames == 0 ) {

                        // IN IT EMULATION, CHANGE TO 1.  OTHERWISE QUIT

                        if ( VersionEmulation != 3 ) { break; }

                        NoteCutFrames = 1;
                    }

                    if ( ((CurrSpeed - TicksLeft) / 6) == NoteCutFrames ) {

                        MChanNoteCut ( MChan );
                    }

                    break;

            }
        }

}


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// ITPreSpecial
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void ITPreSpecial (
        uint32 Track
        ) {

        // Initialize the special command Sxy

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        uint8 NoteDelayFrames;

        // АБВллллллллллллл CODE лллллллллллллВБА


        GetCMDData ( Track );

        GetOldData (
                Track,
                51
                );

        switch ( CMDData.byte[0] >> 4 ) {

            case 13:    // Tick Delay

                NoteDelayFrames = CMDData.byte[0] & 15;

                if ( VersionEmulation == 3 ) {

                    // UNDER IT EMULATION ONLY

                    if ( NoteDelayFrames == 0 ) {
                        NoteDelayFrames = 1;
                    }

                } else {

                    // UNDER ST3 EMULATION ONLY

                    if ( NoteDelayFrames == 0 ) {

                        TrackTicksLeft [Track] = -1;
                        break;

                    }
                }

                TrackTicksLeft [Track] = NoteDelayFrames * 6;

                if ( TrackFast.Process < Track ) {
                    TrackFast.Process = Track + 1;
                    TrackFast.Decrease = Track + 1;
                }

        }

}


