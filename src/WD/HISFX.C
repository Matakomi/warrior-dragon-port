// Functions to play sound effects

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// PlaySoundEffect
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL PlaySoundEffect (
        uint8   Type        // Type of sound effect to play
        ) {

        // АБВллллллллллллл DESCRIPTION лллллллллллллВБА

        // This plays back the specified sound effect.

        // АБВллллллллллллл LOCAL VARIABLES лллллллллллллВБА

        static struct {
                uint32 DataID;      // Data ID of sound effect with DATASERV
                uint32 Size;        // Size of effect in bytes
                uint8  Volume;      // Volume to play sound
                uint8  One;         // TRUE if only allowed to play one
                } SFX[] = {

                {   DATAID_SFXLETTER1,      4246,   16, TRUE    },
                {   DATAID_SFXLETTER2,      8494,   28, TRUE    },
                {   DATAID_SFXHEAL,         59042,  42, FALSE   },
                {   DATAID_SFXBUY,          34348,  32, FALSE   },
                {   DATAID_SFXHIT,          19944,  48, TRUE    },
                {   DATAID_SFXMISS,         20382,  48, FALSE   },
                {   DATAID_SFXEHIT,         21704,  48, TRUE    },
                {   DATAID_SFXEMISS,        20100,  48, FALSE   },
                {   DATAID_SFXSEL,          7926,   32, TRUE    },
                {   DATAID_SFXRECV,         34536,  40, FALSE   },
                {   DATAID_SFXTCHEST,       23516,  70, FALSE   }
                };

        uint8 Channel;

        uint8 Volume;
        uint8 Pan;
        uint8 Status;

        static uint16 LastChannelLeft;
        static uint16 LastChannelRight;

        static uint8 Letter1Repeat;     // Make it play only every 4th LETTER1
	uint32 Size;

        // АБВллллллллллллл CODE лллллллллллллВБА

        if ( SFX[Type].DataID == DATAID_SFXLETTER1 ) {

            Letter1Repeat++;

            if ( Letter1Repeat % 3 ) {

                return;
            }
        }

        DATASERV_LoadData (
                DATATYPE_SFX,
                1,
                SFX[Type].DataID
                );

        if ( LastChannelLeft != 0xFFFF && SFX[Type].One ) {

            // Stop last channel if it is owned by a sound effect

            Playback_ChannelGet (
                    LastChannelLeft,
                    &Volume,
                    &Pan,
                    &Status
                    );

            if ( Status == 1 ) {

                Playback_ChannelSet (
                        LastChannelLeft,
                        -1,
                        -1,
                        0
                        );

                Playback_ChannelSet (
                        LastChannelRight,
                        -1,
                        -1,
                        0
                        );
            }

            LastChannelLeft = -1;
        }


        // port: a replacement effect may have another length
        Size = Mods_SoundSize ( SFX[Type].DataID, SFX[Type].Size );

        Playback_StartSFX (
                DATASERV_GetPointer (
                        DATATYPE_SFX,
                        SFX[Type].DataID
                        ),
                22050 * 256,
                SFX[Type].Volume,
                0,
                4,
                0,
                Size / 2,
                &Channel
                );

        if ( SFX[Type].One ) { LastChannelLeft = Channel; }

        Playback_StartSFX (
                (uint8 *) DATASERV_GetPointer (
                        DATATYPE_SFX,
                        SFX[Type].DataID
                        ) + (Size / 2),
                22050 * 256,
                SFX[Type].Volume,
                128,
                4,
                0,
                Size / 2,
                &Channel
                );

        if ( SFX[Type].One ) { LastChannelRight = Channel; }

}
