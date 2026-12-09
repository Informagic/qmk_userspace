#ifndef NEO2CHARS_H
#define NEO2CHARS_H

#include QMK_KEYBOARD_H

/*
 * Entries backed by unicode_map[] in neo2chars.c.
 *
 * Keep this enum and unicode_map[] in exactly the same order.
 */
enum unicode_names {
    NEO2_L1_AND_2_AE_LOWERCASE,
    NEO2_L1_AND_2_AE_UPPERCASE,
    NEO2_L1_AND_2_OE_LOWERCASE,
    NEO2_L1_AND_2_OE_UPPERCASE,
    NEO2_L1_AND_2_UE_LOWERCASE,
    NEO2_L1_AND_2_UE_UPPERCASE,
    NEO2_L1_AND_2_SS_LOWERCASE,
    NEO2_L1_AND_2_SS_UPPERCASE,
    NEO2_L1_AND_2_BULLET,
    NEO2_L1_AND_2_DEGREE,
    NEO2_L1_AND_2_SECTION,
    NEO2_L1_AND_2_ANGLEQUOTE_RIGHT,
    NEO2_L1_AND_2_ANGLEQUOTE_LEFT,
    NEO2_L1_AND_2_EURO,
    NEO2_L1_AND_2_DOUBLEQUOTE_LOW,
    NEO2_L1_AND_2_DOUBLEQUOTE_LEFT,
    NEO2_L1_AND_2_DOUBLEQUOTE_RIGHT,
    NEO2_L1_AND_2_DASH_EN,
    NEO2_L1_AND_2_DASH_EM
};

/* NEO levels 1 and 2. */
#define NEO2_SS \
    UP(NEO2_L1_AND_2_SS_LOWERCASE, NEO2_L1_AND_2_SS_UPPERCASE)

#define NEO2_AE \
    UP(NEO2_L1_AND_2_AE_LOWERCASE, NEO2_L1_AND_2_AE_UPPERCASE)

#define NEO2_OE \
    UP(NEO2_L1_AND_2_OE_LOWERCASE, NEO2_L1_AND_2_OE_UPPERCASE)

#define NEO2_UE \
    UP(NEO2_L1_AND_2_UE_LOWERCASE, NEO2_L1_AND_2_UE_UPPERCASE)

/* NEO level 3. */
#define NEO2_L3_ELLIPSIS UC(0x2026)

/* NEO level 4. */
#define NEO2_L4_FEMININE_ORDINAL  UC(0x00AA)  /* ª */
#define NEO2_L4_MASCULINE_ORDINAL UC(0x00BA)  /* º */
#define NEO2_L4_NUMERO_SIGN       KC_NO       /* №, not yet implemented */
#define NEO2_L4_MIDDLE_DOT        UC(0x00B7)  /* · */
#define NEO2_L4_BRITISH_POUND     UC(0x00A3)  /* £ */
#define NEO2_L4_CURRENCY_SIGN     UC(0x00A4)  /* ¤ */
#define NEO2_L4_INV_EXCLAMATION   UC(0x00A1)  /* ¡ */
#define NEO2_L4_INV_QUESTIONMARK  UC(0x00BF)  /* ¿ */
#define NEO2_L4_EN_DASH           UC(0x2013)  /* – */

/*
 * Returns false when the module has consumed the event completely.
 * Returns true when normal keymap processing should continue.
 */
bool process_neo2_character(uint16_t keycode, keyrecord_t *record);

/* Discard a pending accent without emitting it. */
void cancel_neo2_accent(void);

#endif
