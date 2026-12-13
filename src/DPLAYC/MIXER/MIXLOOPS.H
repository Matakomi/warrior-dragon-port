// This is the header file for MIXLOOPS.C



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// GLOBAL VARIABLES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


#if CPU == OTHER

    qword ( *addmixtable[] ) (
            void * Source,
            void * Destination,
            uint32 Step,
            uint16 SourcePrecision,
            uint8 MixType
            ) = {

            mix8m,      mix16m,     mix8s,      mix16s,
            mix8mLI,    mix16mLI,   mix8sLI,    mix16sLI,
            mix8mQI,    mix16mQI,   mix8sQI,    mix16sQI,
            mix8mHI,    mix16mHI,   mix8sHI,    mix16sHI

            };


    qword ( *zeromixtable[] ) (
            void * Source,
            void * Destination,
            uint32 Step,
            uint16 SourcePrecision,
            uint8 MixType
            ) = {

            zmix8m,     zmix16m,    zmix8s,     zmix16s,
            zmix8mLI,   zmix16mLI,  zmix8sLI,   zmix16sLI,
            zmix8mQI,   zmix16mQI,  zmix8sQI,   zmix16sQI,
            zmix8mHI,   zmix16mHI,  zmix8sHI,   zmix16sHI

            };


    void ( *addmixtableVR[] ) (
            uint8 MixType,
            sint8 * Source,
            sint32 * Destination,
            uint16 SourcePrecision
            ) = {

            mix8mVR,    mix16mVR,   mix8sVR,    mix16sVR,
            mix8mLIVR,  mix16mLIVR, mix8sLIVR,  mix16sLIVR,
            mix8mQIVR,  mix16mQIVR, mix8sQIVR,  mix16sQIVR,
            mix8mHIVR,  mix16mHIVR, mix8sHIVR,  mix16sHIVR

            };

    void ( *zeromixtableVR[] ) (
            uint8 MixType,
            sint8 * Source,
            sint32 * Destination,
            uint16 SourcePrecision
            ) = {

            zmix8mVR,   zmix16mVR,      zmix8sVR,   zmix16sVR,
            zmix8mLIVR, zmix16mLIVR,    zmix8sLIVR, zmix16sLIVR,
            zmix8mQIVR, zmix16mQIVR,    zmix8sQIVR, zmix16sQIVR,
            zmix8mHIVR, zmix16mHIVR,    zmix8sHIVR, zmix16sHIVR

            };

    void ( *adjustmixtableVR[] ) () = {

            amix8mVR,   amix16mVR,      amix8sVR,   amix16sVR,
            amix8mLIVR, amix16mLIVR,    amix8sLIVR, amix16sLIVR,
            amix8mQIVR, amix16mQIVR,    amix8sQIVR, amix16sQIVR,
            amix8mHIVR, amix16mHIVR,    amix8sHIVR, amix16sHIVR

            };

#endif


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


