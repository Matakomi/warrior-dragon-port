// Header file for CASTLE.C

// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void TOPLEVEL CastleMapFunction (
        MAP *   Map,        // Map to act on
        uint8   MapMessage  // Message determining how to behave
        );

void TOPLEVEL CastleNPC1 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        );

void TOPLEVEL CastleNPC2 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        );

void TOPLEVEL CastleNPC3 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        );

void TOPLEVEL CastleNPC4 (
        NPC * npc,          // NPC to act on
        uint32  Index,      // Index identifier of NPC
        uint8   NPCMessage  // Message sent to NPC
        );


