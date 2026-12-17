#ifndef GUARD_CONSTANTS_MEGA_STONE_GIVER_H
#define GUARD_CONSTANTS_MEGA_STONE_GIVER_H

// Results of special GetMegaStoneForLeadMon, returned in VAR_RESULT
#define MEGA_STONE_GIVER_NO_MON          0 // First party slot is empty or an Egg
#define MEGA_STONE_GIVER_CANT_MEGA       1 // Species has no Mega Evolution
#define MEGA_STONE_GIVER_NO_STONE_NEEDED 2 // Mega Evolves without a stone (e.g. Rayquaza via Dragon Ascent)
#define MEGA_STONE_GIVER_HAS_ALL         3 // Player already owns every stone this species uses
#define MEGA_STONE_GIVER_FOUND           4 // Stone to give is in VAR_0x8006

#endif // GUARD_CONSTANTS_MEGA_STONE_GIVER_H
