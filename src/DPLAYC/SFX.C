// Routines dedicated to external sounds

/*

 SFXQueue is a list of external sound data which is stored in a self-expanding
 queue.  Each block contains data for 16 ready SFX.  The block is
 sizeof (SFXQueue) bytes long.  If the SampleLocation field is zero,
 then that means the current entry is unused.  The Next member is a forward
 index to the next block.  This is set to zero if there is none.

 Queuing new SFX:
 Check to see if the channel is already empty.  If so, initialize the channel
 with the new SFX.  If it isn't, search through the first queue for an empty
 entry.  If there is one, put the info there.  If there isn't, check if the
 ForwardIndex field is zero.  If not, repeat the process with the next block.
 If so, allocate a new block, zero it out, and store the info in the first
 entry.

 Processing the queue:
 Whenever a wave ends during mixing time, it should search through the
 entire queue to find the first queued wave for that channel and initialize
 it for that channel.  It then has to zero out the entry and then fix the
 queue to remove the holes by making all later entries "fall" into the
 empty slots.

*/

