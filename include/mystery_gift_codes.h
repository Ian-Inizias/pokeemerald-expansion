#ifndef GUARD_MYSTERY_GIFT_CODES_H
#define GUARD_MYSTERY_GIFT_CODES_H

#include "constants/mystery_gift_codes.h"

struct MysteryGiftCode
{
    u16 phrase[NUM_QUESTIONNAIRE_WORDS]; // Easy Chat words the player must enter on the questionnaire
    u16 flag;                            // Set once the gift has been received, so each code works once
    struct PokemonTemplate mon;          // The Pokémon handed out
};

// Returns the index of the code matching the given questionnaire phrase, or -1 if none match.
s32 MysteryGiftCode_FindMatch(const u16 *phrase);
bool32 MysteryGiftCode_IsRedeemed(u32 index);

// Specials
void GiveMysteryGiftCodeMon(void);

#endif // GUARD_MYSTERY_GIFT_CODES_H
