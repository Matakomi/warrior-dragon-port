// Middle layer Commands routines pertaining to uninitializing commands
// CHECKED


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// UCMDNull
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


void UCMDNull (
        uint32 MChan,
        uint32 CMDSlot
        ) {

        // do nothing except clear the slot

        MChanRecCom1ACS ( MChan, CMDSlot ) = 0;

}

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// UGCMDNull
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА


void UGCMDNull (
        uint32 MChan,
        uint32 CMDSlot
        ) {

        // do nothing except clear the general slot

        GCommands1[CMDSlot] = 0;

}
