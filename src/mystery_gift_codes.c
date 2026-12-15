#include "global.h"
#include "event_data.h"
#include "mystery_gift_codes.h"
#include "pokemon.h"
#include "script_pokemon_util.h"
#include "string_util.h"
#include "constants/easy_chat.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/pokeball.h"

/*
 * Gift codes redeemable at the questionnaire on the counter of every Poké Mart.
 * The player enters the four Easy Chat words of the phrase, in order.
 *
 * To add a new code:
 *   1. Pick 4 words from groups that are always unlocked (TRAINER..ADJECTIVES in
 *      include/constants/easy_chat.h). Pokémon names only appear once seen in the
 *      Pokédex, and move/event words only after beating the game.
 *   2. Free up a flag in include/constants/flags.h for the "received" state.
 *   3. Add an entry below. Any field of struct PokemonTemplate can be set.
 */

// Regular randomized/default behavior for template fields where 0 would mean something else.
// Always set .ivs explicitly too (RANDOM_IVS or PERFECT_IVS), otherwise they will all be 0.
#define GIFT_MON_DEFAULTS                                              \
    .gender = MON_GENDER_RANDOM,                                       \
    .nature = NATURE_RANDOM,                                           \
    .moves = {MOVE_DEFAULT, MOVE_DEFAULT, MOVE_DEFAULT, MOVE_DEFAULT}, \
    .origin = GIFTMON_ORIGIN

#define RANDOM_IVS  {USE_RANDOM_IVS, USE_RANDOM_IVS, USE_RANDOM_IVS, USE_RANDOM_IVS, USE_RANDOM_IVS, USE_RANDOM_IVS}
#define PERFECT_IVS {MAX_PER_STAT_IVS, MAX_PER_STAT_IVS, MAX_PER_STAT_IVS, MAX_PER_STAT_IVS, MAX_PER_STAT_IVS, MAX_PER_STAT_IVS}

static const struct MysteryGiftCode sMysteryGiftCodes[] =
{
    // "MYSTERY STEEL BUG SHINE" -> Shiny Scyther, 6x31 IVs, holding a Metal Coat
    {
        .phrase = {EC_WORD_MYSTERY, EC_WORD_STEEL, EC_WORD_BUG, EC_WORD_SHINE},
        .flag = FLAG_MYSTERY_GIFT_1,
        .mon =
        {
            GIFT_MON_DEFAULTS,
            .species = SPECIES_SCYTHER,
            .level = 25,
            .heldItem = ITEM_METAL_COAT,
            .isShiny = TRUE,
            .doNotUseDefaultShinyness = TRUE,
            .ivs = PERFECT_IVS,
        },
    },
};

s32 MysteryGiftCode_FindMatch(const u16 *phrase)
{
    u32 i, j;

    for (i = 0; i < ARRAY_COUNT(sMysteryGiftCodes); i++)
    {
        for (j = 0; j < NUM_QUESTIONNAIRE_WORDS; j++)
        {
            if (sMysteryGiftCodes[i].phrase[j] != phrase[j])
                break;
        }
        if (j == NUM_QUESTIONNAIRE_WORDS)
            return i;
    }
    return -1;
}

// Input:  VAR_0x8005 = code index (set by the questionnaire)
// Output: VAR_RESULT = MON_GIVEN_TO_PARTY / MON_GIVEN_TO_PC / MON_CANT_GIVE
//         VAR_TEMP_TRANSFERRED_SPECIES and STR_VAR_1 = species given
void GiveMysteryGiftCodeMon(void)
{
    const struct MysteryGiftCode *code;
    struct PokemonTemplate monTemplate;

    if (gSpecialVar_0x8005 >= ARRAY_COUNT(sMysteryGiftCodes))
    {
        gSpecialVar_Result = MON_CANT_GIVE;
        return;
    }

    code = &sMysteryGiftCodes[gSpecialVar_0x8005];
    monTemplate = code->mon;
    gSpecialVar_Result = ScriptGiveMonParameterized(B_SIDE_PLAYER, PARTY_SIZE, &monTemplate);

    VarSet(VAR_TEMP_TRANSFERRED_SPECIES, monTemplate.species);
    StringCopy(gStringVar1, GetSpeciesName(monTemplate.species));

    if (gSpecialVar_Result != MON_CANT_GIVE)
        FlagSet(code->flag);
}

bool32 MysteryGiftCode_IsRedeemed(u32 index)
{
    return FlagGet(sMysteryGiftCodes[index].flag);
}
