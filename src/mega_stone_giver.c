#include "global.h"
#include "event_data.h"
#include "item.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "string_util.h"
#include "constants/form_change_types.h"
#include "constants/mega_stone_giver.h"

// Whether the player owns the item anywhere: bag, item PC, or held by a party/boxed Pokémon.
static bool32 PlayerOwnsItem(enum Item item)
{
    u32 i, box, pos;

    if (CheckBagHasItem(item, 1) || CheckPCHasItem(item, 1))
        return TRUE;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) != SPECIES_NONE
         && GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_HELD_ITEM) == item)
            return TRUE;
    }

    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
    {
        for (pos = 0; pos < IN_BOX_COUNT; pos++)
        {
            if (GetBoxMonDataAt(box, pos, MON_DATA_SPECIES) != SPECIES_NONE
             && GetBoxMonDataAt(box, pos, MON_DATA_HELD_ITEM) == item)
                return TRUE;
        }
    }

    return FALSE;
}

// Finds a Mega Stone the lead Pokémon can use that the player doesn't own yet.
// Species with several Mega forms (e.g. Charizard X/Y) get one missing stone per call.
// Output: VAR_RESULT = MEGA_STONE_GIVER_*
//         VAR_0x8006 = Mega Stone to give (if MEGA_STONE_GIVER_FOUND)
//         STR_VAR_1  = lead Pokémon's species name
void GetMegaStoneForLeadMon(void)
{
    enum Species species = GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES_OR_EGG);
    const struct FormChange *formChanges;
    bool32 hasMega = FALSE, needsStone = FALSE;
    u32 i;

    gSpecialVar_0x8006 = ITEM_NONE;

    if (species == SPECIES_NONE || species == SPECIES_EGG)
    {
        gSpecialVar_Result = MEGA_STONE_GIVER_NO_MON;
        return;
    }

    StringCopy(gStringVar1, GetSpeciesName(species));
    formChanges = GetSpeciesFormChanges(species);

    for (i = 0; formChanges != NULL && formChanges[i].method != FORM_CHANGE_TERMINATOR; i++)
    {
        if (formChanges[i].method == FORM_CHANGE_BATTLE_MEGA_EVOLUTION_MOVE)
        {
            hasMega = TRUE;
        }
        else if (formChanges[i].method == FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM)
        {
            hasMega = TRUE;
            needsStone = TRUE;
            if (!PlayerOwnsItem(formChanges[i].param1))
            {
                gSpecialVar_0x8006 = formChanges[i].param1;
                gSpecialVar_Result = MEGA_STONE_GIVER_FOUND;
                return;
            }
        }
    }

    if (!hasMega)
        gSpecialVar_Result = MEGA_STONE_GIVER_CANT_MEGA;
    else if (!needsStone)
        gSpecialVar_Result = MEGA_STONE_GIVER_NO_STONE_NEEDED;
    else
        gSpecialVar_Result = MEGA_STONE_GIVER_HAS_ALL;
}
