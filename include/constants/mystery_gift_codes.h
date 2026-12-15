#ifndef GUARD_CONSTANTS_MYSTERY_GIFT_CODES_H
#define GUARD_CONSTANTS_MYSTERY_GIFT_CODES_H

// Values written to VAR_0x8004 after the player fills out the Poké Mart questionnaire.
#define QUESTIONNAIRE_RESULT_NONE                0 // No special phrase
#define QUESTIONNAIRE_RESULT_MYSTERY_EVENT       1 // Vanilla, unused in Emerald
#define QUESTIONNAIRE_RESULT_MYSTERY_GIFT        2 // Vanilla "LINK TOGETHER WITH ALL"
#define QUESTIONNAIRE_RESULT_GIFT_CODE           3 // Valid gift code, index in VAR_0x8005
#define QUESTIONNAIRE_RESULT_GIFT_CODE_REDEEMED  4 // Valid gift code that was already redeemed

#endif // GUARD_CONSTANTS_MYSTERY_GIFT_CODES_H
