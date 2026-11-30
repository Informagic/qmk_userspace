#include "keymap.h"

const uint32_t PROGMEM unicode_map[] = {
    [NEO2_L1_AND_2_AE_LOWERCASE]      = 0x00E4, /* ä */
    [NEO2_L1_AND_2_AE_UPPERCASE]      = 0x00C4, /* Ä */
    [NEO2_L1_AND_2_OE_LOWERCASE]      = 0x00F6, /* ö */
    [NEO2_L1_AND_2_OE_UPPERCASE]      = 0x00D6, /* Ö */
    [NEO2_L1_AND_2_UE_LOWERCASE]      = 0x00FC, /* ü */
    [NEO2_L1_AND_2_UE_UPPERCASE]      = 0x00DC, /* Ü */
    [NEO2_L1_AND_2_SS_LOWERCASE]      = 0x00DF, /* ß */
    [NEO2_L1_AND_2_SS_UPPERCASE]      = 0x1E9E, /* ẞ */
    [NEO2_L1_AND_2_BULLET]            = 0x2022, /* • */
    [NEO2_L1_AND_2_DEGREE]            = 0x00B0, /* ° */
    [NEO2_L1_AND_2_SECTION]           = 0x00A7, /* § */
    [NEO2_L1_AND_2_ANGLEQUOTE_RIGHT]  = 0x00BB, /* » */
    [NEO2_L1_AND_2_ANGLEQUOTE_LEFT]   = 0x00AB, /* « */
    [NEO2_L1_AND_2_EURO]              = 0x20AC, /* € */
    [NEO2_L1_AND_2_DOUBLEQUOTE_LOW]   = 0x201E, /* „ */
    [NEO2_L1_AND_2_DOUBLEQUOTE_LEFT]  = 0x201C, /* “ */
    [NEO2_L1_AND_2_DOUBLEQUOTE_RIGHT] = 0x201D, /* ” */
    [NEO2_L1_AND_2_DASH_EN]           = 0x2013, /* – */
    [NEO2_L1_AND_2_DASH_EM]           = 0x2014  /* — */
};

typedef enum {
    ACCENT_NONE,
    ACCENT_ACUTE,
    ACCENT_GRAVE,
    ACCENT_CIRCUMFLEX,
    ACCENT_CEDILLA,
    ACCENT_TILDE,
    ACCENT_CARON
} accent_t;

typedef struct {
    uint16_t keycode;
    uint16_t lowercase;
    uint16_t uppercase;
} accent_entry_t;

static accent_t pending_accent = ACCENT_NONE;
static uint16_t suppressed_release_keycode = KC_NO;

static const accent_entry_t acute_map[] PROGMEM = {
    {KC_A, 0x00E1, 0x00C1}, /* á Á */
    {KC_C, 0x0107, 0x0106}, /* ć Ć */
    {KC_E, 0x00E9, 0x00C9}, /* é É */
    {KC_I, 0x00ED, 0x00CD}, /* í Í */
    {KC_L, 0x013A, 0x0139}, /* ĺ Ĺ */
    {KC_N, 0x0144, 0x0143}, /* ń Ń */
    {KC_O, 0x00F3, 0x00D3}, /* ó Ó */
    {KC_R, 0x0155, 0x0154}, /* ŕ Ŕ */
    {KC_S, 0x015B, 0x015A}, /* ś Ś */
    {KC_U, 0x00FA, 0x00DA}, /* ú Ú */
    {KC_Y, 0x00FD, 0x00DD}, /* ý Ý */
    {KC_Z, 0x017A, 0x0179}  /* ź Ź */
};

static const accent_entry_t grave_map[] PROGMEM = {
    {KC_A, 0x00E0, 0x00C0}, /* à À */
    {KC_E, 0x00E8, 0x00C8}, /* è È */
    {KC_I, 0x00EC, 0x00CC}, /* ì Ì */
    {KC_O, 0x00F2, 0x00D2}, /* ò Ò */
    {KC_U, 0x00F9, 0x00D9}  /* ù Ù */
};

static const accent_entry_t circumflex_map[] PROGMEM = {
    {KC_A, 0x00E2, 0x00C2}, /* â Â */
    {KC_E, 0x00EA, 0x00CA}, /* ê Ê */
    {KC_I, 0x00EE, 0x00CE}, /* î Î */
    {KC_O, 0x00F4, 0x00D4}, /* ô Ô */
    {KC_U, 0x00FB, 0x00DB}  /* û Û */
};

static const accent_entry_t cedilla_map[] PROGMEM = {
    {KC_C, 0x00E7, 0x00C7}, /* ç Ç */
    {KC_N, 0x0146, 0x0145}, /* ņ Ņ */
    {KC_S, 0x015F, 0x015E}, /* ş Ş */
    {KC_T, 0x0163, 0x0162}  /* ţ Ţ */
};

static const accent_entry_t tilde_map[] PROGMEM = {
    {KC_A, 0x00E3, 0x00C3}, /* ã Ã */
    {KC_I, 0x0129, 0x0128}, /* ĩ Ĩ */
    {KC_N, 0x00F1, 0x00D1}, /* ñ Ñ */
    {KC_O, 0x00F5, 0x00D5}, /* õ Õ */
    {KC_U, 0x0169, 0x0168}  /* ũ Ũ */
};

static const accent_entry_t caron_map[] PROGMEM = {
    {KC_C, 0x010D, 0x010C}, /* č Č */
    {KC_D, 0x010F, 0x010E}, /* ď Ď */
    {KC_E, 0x011B, 0x011A}, /* ě Ě */
    {KC_L, 0x013E, 0x013D}, /* ľ Ľ */
    {KC_N, 0x0148, 0x0147}, /* ň Ň */
    {KC_R, 0x0159, 0x0158}, /* ř Ř */
    {KC_S, 0x0161, 0x0160}, /* š Š */
    {KC_T, 0x0165, 0x0164}, /* ť Ť */
    {KC_Z, 0x017E, 0x017D}  /* ž Ž */
};

#define ACCENT_TABLE_SIZE(table) \
    ((uint8_t)(sizeof(table) / sizeof((table)[0])))

static bool shift_is_active(void) {
    uint8_t modifiers =
        get_mods() |
        get_weak_mods() |
        get_oneshot_mods();

    return (modifiers & MOD_MASK_SHIFT) != 0;
}

static accent_t accent_from_keycode(uint16_t keycode, bool shifted) {
    switch (keycode) {
        case NEO2_ACUTE_CEDILLA:
            return shifted ? ACCENT_CEDILLA : ACCENT_ACUTE;
        case NEO2_GRAVE_TILDE:
            return shifted ? ACCENT_TILDE : ACCENT_GRAVE;
        case NEO2_CIRCUMFLEX_CARON:
            return shifted ? ACCENT_CARON : ACCENT_CIRCUMFLEX;
        default:
            return ACCENT_NONE;
    }
}

static uint16_t spacing_accent_codepoint(accent_t accent) {
    switch (accent) {
        case ACCENT_ACUTE:      return 0x00B4; /* ´ */
        case ACCENT_GRAVE:      return 0x0060; /* ` */
        case ACCENT_CIRCUMFLEX: return 0x005E; /* ^ */
        case ACCENT_CEDILLA:    return 0x00B8; /* ¸ */
        case ACCENT_TILDE:      return 0x007E; /* ~ */
        case ACCENT_CARON:      return 0x02C7; /* ˇ */
        default:                return 0;
    }
}

static uint16_t lookup_in_table(
    const accent_entry_t *table,
    uint8_t count,
    uint16_t keycode,
    bool uppercase
) {
    for (uint8_t index = 0; index < count; index++) {
        uint16_t candidate = pgm_read_word(&table[index].keycode);

        if (candidate == keycode) {
            return pgm_read_word(
                uppercase
                    ? &table[index].uppercase
                    : &table[index].lowercase
            );
        }
    }

    return 0;
}

static uint16_t lookup_accent_codepoint(
    accent_t accent,
    uint16_t keycode,
    bool uppercase
) {
    switch (accent) {
        case ACCENT_ACUTE:
            return lookup_in_table(
                acute_map,
                ACCENT_TABLE_SIZE(acute_map),
                keycode,
                uppercase
            );
        case ACCENT_GRAVE:
            return lookup_in_table(
                grave_map,
                ACCENT_TABLE_SIZE(grave_map),
                keycode,
                uppercase
            );
        case ACCENT_CIRCUMFLEX:
            return lookup_in_table(
                circumflex_map,
                ACCENT_TABLE_SIZE(circumflex_map),
                keycode,
                uppercase
            );
        case ACCENT_CEDILLA:
            return lookup_in_table(
                cedilla_map,
                ACCENT_TABLE_SIZE(cedilla_map),
                keycode,
                uppercase
            );
        case ACCENT_TILDE:
            return lookup_in_table(
                tilde_map,
                ACCENT_TABLE_SIZE(tilde_map),
                keycode,
                uppercase
            );
        case ACCENT_CARON:
            return lookup_in_table(
                caron_map,
                ACCENT_TABLE_SIZE(caron_map),
                keycode,
                uppercase
            );
        default:
            return 0;
    }
}

static void send_unicode_unmodified(uint32_t codepoint) {
    uint8_t saved_mods         = get_mods();
    uint8_t saved_weak_mods    = get_weak_mods();
    uint8_t saved_oneshot_mods = get_oneshot_mods();

    clear_mods();
    clear_weak_mods();
    clear_oneshot_mods();
    send_keyboard_report();

    register_unicode(codepoint);

    set_mods(saved_mods);
    set_weak_mods(saved_weak_mods);
    set_oneshot_mods(saved_oneshot_mods);
    send_keyboard_report();
}

static void send_spacing_accent(accent_t accent) {
    uint16_t codepoint = spacing_accent_codepoint(accent);

    if (codepoint != 0) {
        send_unicode_unmodified(codepoint);
    }
}

static bool is_passthrough_modifier(uint16_t keycode) {
    switch (keycode) {
        case KC_LSFT:
        case KC_RSFT:
        case KC_LCTL:
        case KC_RCTL:
        case KC_LALT:
        case KC_RALT:
        case KC_LGUI:
        case KC_RGUI:
        case MO(NEO2_LAYER_3):
        case MO(NEO2_LAYER_4):
        case MO(FKEYS):
            return true;
        default:
            return false;
    }
}

void cancel_neo2_accent(void) {
    pending_accent = ACCENT_NONE;
    suppressed_release_keycode = KC_NO;
}

static bool process_neo2_character_core(uint16_t keycode, keyrecord_t *record) {
    bool shifted = shift_is_active();
    accent_t selected_accent = accent_from_keycode(keycode, shifted);

    if (selected_accent != ACCENT_NONE) {
        if (record->event.pressed) {
            if (pending_accent != ACCENT_NONE) {
                send_spacing_accent(pending_accent);
            }
            pending_accent = selected_accent;
        }
        return false;
    }

    if (!record->event.pressed &&
        keycode == suppressed_release_keycode) {
        suppressed_release_keycode = KC_NO;
        return false;
    }

    if (pending_accent == ACCENT_NONE) {
        return true;
    }

    if (is_passthrough_modifier(keycode)) {
        return true;
    }

    if ((keycode == THUMB_SPACE_LEFT ||
         keycode == THUMB_SPACE_RIGHT) &&
        record->tap.count == 0) {
        return true;
    }

    if (!record->event.pressed) {
        return true;
    }

    if (keycode == KC_ESCAPE) {
        pending_accent = ACCENT_NONE;
        suppressed_release_keycode = keycode;
        return false;
    }

    if (keycode == KC_SPACE ||
        keycode == THUMB_SPACE_LEFT ||
        keycode == THUMB_SPACE_RIGHT) {
        accent_t accent = pending_accent;

        pending_accent = ACCENT_NONE;
        suppressed_release_keycode = keycode;

        send_spacing_accent(accent);
        return false;
    }

    led_t host_leds = host_keyboard_led_state();
    bool uppercase = shifted ^ host_leds.caps_lock;

    uint16_t codepoint = lookup_accent_codepoint(
        pending_accent,
        keycode,
        uppercase
    );

    if (codepoint != 0) {
        pending_accent = ACCENT_NONE;
        suppressed_release_keycode = keycode;

        send_unicode_unmodified(codepoint);
        return false;
    }

    accent_t accent = pending_accent;
    pending_accent = ACCENT_NONE;

    send_spacing_accent(accent);
    return true;
}

static bool neo2_pair_codepoint(uint16_t keycode, bool upper, uint32_t *codepoint) {
    uint8_t index;

    switch (keycode) {
        case NEO2_AE:
            index = upper ? NEO2_L1_AND_2_AE_UPPERCASE : NEO2_L1_AND_2_AE_LOWERCASE;
            break;
        case NEO2_OE:
            index = upper ? NEO2_L1_AND_2_OE_UPPERCASE : NEO2_L1_AND_2_OE_LOWERCASE;
            break;
        case NEO2_UE:
            index = upper ? NEO2_L1_AND_2_UE_UPPERCASE : NEO2_L1_AND_2_UE_LOWERCASE;
            break;
        case NEO2_SS:
            index = upper ? NEO2_L1_AND_2_SS_UPPERCASE : NEO2_L1_AND_2_SS_LOWERCASE;
            break;
        default:
            return false;
    }

    *codepoint = pgm_read_dword(&unicode_map[index]);
    return true;
}

bool process_neo2_character(uint16_t keycode, keyrecord_t *record) {
    if (!process_neo2_character_core(keycode, record)) {
        return false;
    }

    uint32_t codepoint;
    bool upper = shift_is_active() ^ host_keyboard_led_state().caps_lock;

    if (neo2_pair_codepoint(keycode, upper, &codepoint)) {
        if (record->event.pressed) {
            send_unicode_unmodified(codepoint);
        }
        return false;
    }

    /* UC(c) is 0x8000|c. With UNICODEMAP_ENABLE and no UM() keys in use,
       0xC000 and above are UP() pairs, so only 0x8000..0xBFFF is UC(). */
    if (IS_QK_UNICODEMAP(keycode)) {
        if (record->event.pressed) {
            send_unicode_unmodified(QK_UNICODE_GET_CODE_POINT(keycode));
        }
        return false;
    }

    return true;
}
