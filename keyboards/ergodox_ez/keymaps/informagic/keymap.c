#include "keymap.h"

#ifdef CONSOLE_ENABLE
#    include "print.h"

static const char *layer_name(uint8_t layer) {
    switch (layer) {
        case NEO2_LAYER_1_AND_2: return "BASE";
        case NEO2_LAYER_3:       return "NEO3";
        case NEO2_LAYER_4:       return "NEO4";
        case NEO2_LAYER_5:       return "NEO5";
        case NEO2_LAYER_6:       return "NEO6";
        case DE_NORMAL:          return "US";
        case FKEYS:              return "FN";
        default:                 return "UNKNOWN";
    }
}
#endif

static bool process_long_thumb_enter(uint16_t keycode, keyrecord_t *record);
static void arm_thumb_space_repeat(uint16_t keycode, keyrecord_t *record);
static void update_status_leds(layer_state_t state);
#ifdef INFORMAGIC_HAS_SHINE_STRIP
static void set_layer_underglow(layer_state_t state);
#endif

#define THUMB_REPEAT_TERM 200

static uint16_t left_thumb_last_tap  = 0;
static uint16_t right_thumb_last_tap = 0;

static bool left_thumb_repeat_armed  = false;
static bool right_thumb_repeat_armed = false;

static bool left_thumb_repeating     = false;
static bool right_thumb_repeating    = false;

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
/* Keymap 0: Basic layer
 *
 * ,--------------------------------------------------.           ,--------------------------------------------------.
 * | Esc    |   1  |   2  |   3  |   4  |   5  | ́ /c  |           | ̀ /̃   |   6  |   7  |   8  |   9  |   0  |   -/—  |
 * |--------+------+------+------+------+-------------|           |------+------+------+------+------+------+--------|
 * | ̂ /c    |   X  |   V  |   L  |   C  |   W  |  L4  |           |  L4  |   Y  |   U  |   I  |   O  |   P  |   \    |
 * |--------+------+------+------+------+------|      |           |      |------+------+------+------+------+--------|
 * | Tab    |   A  |   S  |   D  |   F  |   G  |------|           |------|   H  |   J  |   K  |   L  |; / L2|' / Cmd |
 * |--------+------+------+------+------+------| Hyper|           | Meh  |------+------+------+------+------+--------|
 * | LShift |Z/Ctrl|   X  |   C  |   V  |   B  |      |           |      |   N  |   M  |   ,  |   .  |//Ctrl| RShift |
 * `--------+------+------+------+------+-------------'           `-------------+------+------+------+------+--------'
 *   |Grv/L1|  '"  |AltShf| Left | Right|                                       |  Up  | Down |   [  |   ]  | ~L1  |
 *   `----------------------------------'                                       `----------------------------------'
 *                                        ,-------------.       ,-------------.
 *                                        | App  | LGui |       | Alt  |Ctrl/Esc|
 *                                 ,------|------|------|       |------+--------+------.
 *                                 |      |      | Home |       | PgUp |        |      |
 *                                 | Space|Backsp|------|       |------|  Tab   |Enter |
 *                                 |      |ace   | End  |       | PgDn |        |      |
 *                                 `--------------------'       `----------------------'
 */
    [NEO2_LAYER_1_AND_2] = LAYOUT_ergodox_pretty(
        KC_ESCAPE,              NEO2_1,         NEO2_2,         NEO2_3,         NEO2_4,         NEO2_5,         NEO2_ACUTE_CEDILLA,                         NEO2_GRAVE_TILDE,   NEO2_6,         NEO2_7,         NEO2_8,         NEO2_9,             NEO2_0,        NEO2_MINUS,
        NEO2_CIRCUMFLEX_CARON,  KC_X,           KC_V,           KC_L,           KC_C,           KC_W,           MO(NEO2_LAYER_4),                           MO(NEO2_LAYER_4),   KC_K,           KC_H,           KC_G,           KC_F,               KC_Q,          NEO2_SS,
        KC_TAB,                 KC_U,           KC_I,           KC_A,           KC_E,           KC_O,                                                                                   KC_S,           KC_N,           KC_R,           KC_T,               KC_D,          KC_Y,
        MO(NEO2_LAYER_3),       NEO2_UE,        NEO2_OE,        NEO2_AE,        KC_P,           KC_Z,           KC_HYPR,                                      KC_MEH,             KC_B,           KC_M,           NEO2_COMMA,     NEO2_DOT,           KC_J,          MO(NEO2_LAYER_3),
        KC_LEFT_GUI,            MO(FKEYS),      KC_TRANSPARENT, KC_UP,          KC_DOWN,                                                                                                                        KC_LEFT,        KC_RIGHT,       KC_TRANSPARENT, MO(FKEYS),           KC_TRANSPARENT,
                                                                                                        KC_TRANSPARENT, DISCO_TOGGLE,   LAG(KC_EQUAL), LAG(KC_MINUS),
                                                                                                                        KC_HOME,        KC_PAGE_UP,
                                                                                THUMB_SPACE_LEFT, MT(MOD_LCTL, KC_DELETE), KC_END,     KC_PGDN,       MT(MOD_RALT, KC_BSPC), THUMB_SPACE_RIGHT
    ),

    [NEO2_LAYER_3] = LAYOUT_ergodox_pretty(
        KC_TRANSPARENT, KC_F1,          KC_F2,          KC_F3,          KC_F4,          KC_F5,          KC_F6,                                          KC_F7,          KC_F8,          KC_F9,          KC_F10,         KC_F11,         KC_F12,         KC_TRANSPARENT,
        KC_TRANSPARENT, NEO2_L3_ELLIPSIS, KC_UNDS,      KC_LBRC,        KC_RBRC,        KC_CIRC,        KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_EXLM,        KC_LABK,        KC_RABK,        KC_EQUAL,       KC_AMPR,        KC_TRANSPARENT,
        KC_TRANSPARENT, KC_BSLS,        KC_SLASH,       KC_LCBR,        KC_RCBR,        KC_ASTR,                                                                        KC_QUES,        KC_LPRN,        KC_RPRN,        KC_MINUS,       KC_COLN,        KC_AT,
        KC_TRANSPARENT, KC_HASH,        KC_DLR,         KC_PIPE,        KC_TILD,        KC_GRAVE,       KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_PLUS,        KC_PERC,        KC_DQUO,        KC_QUOTE,       KC_SCLN,        KC_TRANSPARENT,
        KC_TRANSPARENT, MS_BTN1,        MS_WHLD,        MS_UP,          MS_DOWN,                                                                                        MS_LEFT,        MS_RGHT,        MS_WHLU,        MS_BTN2,        KC_TRANSPARENT,
                                                                                                        KC_TRANSPARENT, HSV_172_255_255, LAG(KC_8), KC_TRANSPARENT,
                                                                                                                        HSV_86_255_128, KC_TRANSPARENT,
                                                                                S(KC_ENT),       UG_VALD,                UG_VALU,      KC_TRANSPARENT, UG_HUEU,        S(KC_ENT)
    ),

    [NEO2_LAYER_4] = LAYOUT_ergodox_pretty(
        KC_NO,   NEO2_L4_FEMININE_ORDINAL, NEO2_L4_MASCULINE_ORDINAL, NEO2_L4_NUMERO_SIGN, NEO2_L4_MIDDLE_DOT, NEO2_L4_BRITISH_POUND, NEO2_L4_CURRENCY_SIGN,                 KC_NO,          KC_NO,                   KC_TAB, KC_PSLS, KC_PAST, KC_PMNS,     KC_NO,
        KC_NO,   KC_PGUP,                  KC_BSPC,                   KC_UP,               KC_DEL,             KC_PGDN,               KC_TRNS,                                   KC_TRNS,        NEO2_L4_INV_EXCLAMATION, KC_7,   KC_8,   KC_9,   KC_PLUS,     NEO2_L4_EN_DASH,
        KC_NO,   KC_HOME,                  KC_LEFT,                   KC_DOWN,             KC_RGHT,            KC_END,                                                                                 NEO2_L4_INV_QUESTIONMARK, KC_4, KC_5, KC_6, KC_COMM, KC_DOT,
        KC_TRNS, KC_ESC,                   KC_TAB,                    KC_INS,              KC_ENT,             C(KC_Z),               KC_NO,                                     KC_NO,          KC_COLN,                 KC_1,   KC_2,   KC_3,   KC_SCLN,     KC_TRNS,
        KC_NO,   KC_TRNS,                  KC_NO,                     KC_NO,               KC_NO,                                                                                                                      KC_NO,          KC_0,              KC_NO,          KC_TRNS,       KC_NO,
                                                                                                        KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
                                                                                                                        KC_TRANSPARENT, KC_TRANSPARENT,
                                                                                LSFT_T(KC_KP_0), KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, RSFT_T(KC_KP_0)
    ),

    [NEO2_LAYER_5] = LAYOUT_ergodox_pretty(
        KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
        KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
        KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
        KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
        KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
                                                                                                        KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
                                                                                                                        KC_TRANSPARENT, KC_TRANSPARENT,
                                                                                KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
    ),

    [NEO2_LAYER_6] = LAYOUT_ergodox_pretty(
        KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, QK_BOOT,
        KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, MS_UP,          KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
        KC_TRANSPARENT, KC_TRANSPARENT, MS_LEFT,        MS_DOWN,        MS_RGHT,        KC_TRANSPARENT,                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_MEDIA_PLAY_PAUSE,
        KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_MEDIA_PREV_TRACK, KC_MEDIA_NEXT_TRACK, KC_TRANSPARENT, KC_TRANSPARENT,
        KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, MS_BTN1,        MS_BTN2,                                                                                                     KC_TRANSPARENT, KC_AUDIO_VOL_DOWN, KC_AUDIO_MUTE, KC_TRANSPARENT, KC_TRANSPARENT,
                                                                                                        KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
                                                                                                                        KC_TRANSPARENT, KC_TRANSPARENT,
                                                                                KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_WWW_BACK
    ),

    [DE_NORMAL] = LAYOUT_ergodox_pretty(
        KC_ESC,
        KC_1, KC_2, KC_3, KC_4, KC_5, KC_6,
        KC_7, KC_8, KC_9, KC_0, KC_MINS, KC_EQL, KC_BSPC,

        KC_TAB,
        KC_Q, KC_W, KC_E, KC_R, KC_T, KC_LBRC,
        KC_RBRC, KC_Y, KC_U, KC_I, KC_O, KC_P, KC_BSLS,

        KC_CAPS,
        KC_A, KC_S, KC_D, KC_F, KC_G,
        KC_H, KC_J, KC_K, KC_L, KC_SCLN, KC_QUOT,

        KC_LSFT,
        KC_Z, KC_X, KC_C, KC_V, KC_B, KC_NO,
        KC_NO, KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH, KC_RSFT,

        KC_LGUI,
        MO(FKEYS),
        KC_LALT,
        KC_LEFT,
        KC_RIGHT,

        KC_UP,
        KC_DOWN,
        KC_RALT,
        MO(FKEYS),
        KC_RGUI,

        KC_APP,
        KC_LGUI,
        KC_RALT,
        KC_RCTL,

        KC_HOME,
        KC_PGUP,

        THUMB_SPACE_LEFT,
        MT(MOD_LCTL, KC_DEL),
        KC_END,
        KC_PGDN,
        MT(MOD_RALT, KC_BSPC),
        THUMB_SPACE_RIGHT
    ),

    [FKEYS] = LAYOUT_ergodox_pretty(
        QK_BOOT,
        KC_F1,  KC_F2,  KC_F3,  KC_F4,  KC_F5,  KC_F6,
        KC_F7,  KC_F8,  KC_F9,  KC_F10, KC_F11, KC_F12,
        BASE_TOGGLE,

        KC_NO,
        KC_F13, KC_F14, KC_F15, KC_F16, KC_F17, KC_F18,
        KC_F19, KC_F20, KC_F21, KC_F22, KC_F23, KC_F24,
        KC_NUM_LOCK,

        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, UC_LINX,
        UC_WINC, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,

        KC_TRANSPARENT,
        UG_TOGG,
        UG_VALD,
        UG_VALU,
        UG_HUED,
        UG_HUEU,
        DISCO_TOGGLE,

        KC_MEDIA_PREV_TRACK,
        KC_MEDIA_PLAY_PAUSE,
        KC_MEDIA_NEXT_TRACK,
        KC_AUDIO_VOL_DOWN,
        KC_AUDIO_MUTE,
        KC_AUDIO_VOL_UP,
        KC_TRANSPARENT,

        KC_NO,
        KC_TRANSPARENT,
        KC_NO,
        KC_NO,
        KC_NO,

        KC_NO,
        KC_NO,
        KC_NO,
        KC_TRANSPARENT,
        KC_NO,

        KC_TRANSPARENT,
        KC_TRANSPARENT,
        KC_TRANSPARENT,
        KC_TRANSPARENT,

        KC_TRANSPARENT,
        KC_TRANSPARENT,

        KC_TRANSPARENT,
        KC_TRANSPARENT,
        KC_TRANSPARENT,
        KC_TRANSPARENT,
        KC_TRANSPARENT,
        KC_TRANSPARENT
    )
};

const uint16_t PROGMEM combo0[] = {
    THUMB_SPACE_LEFT,
    THUMB_SPACE_RIGHT,
    COMBO_END
};

combo_t key_combos[COMBO_COUNT] = {
    COMBO(combo0, KC_ENTER),
};

bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
#ifdef INFORMAGIC_HAS_SHINE_STRIP
    check_disco_mode(keycode, record);
#endif

    switch (keycode) {
        case THUMB_SPACE_LEFT:
            if (record->event.pressed) {
                if (left_thumb_repeat_armed &&
                    timer_elapsed(left_thumb_last_tap) <= THUMB_REPEAT_TERM) {
                    left_thumb_repeat_armed = false;
                    left_thumb_repeating = true;
                    register_code(KC_SPC);
                    return false;
                }

                left_thumb_repeat_armed = false;
            } else if (left_thumb_repeating) {
                unregister_code(KC_SPC);
                left_thumb_repeating = false;
                left_thumb_last_tap = timer_read();
                left_thumb_repeat_armed = true;
                return false;
            }
            break;

        case THUMB_SPACE_RIGHT:
            if (record->event.pressed) {
                if (right_thumb_repeat_armed &&
                    timer_elapsed(right_thumb_last_tap) <= THUMB_REPEAT_TERM) {
                    right_thumb_repeat_armed = false;
                    right_thumb_repeating = true;
                    register_code(KC_SPC);
                    return false;
                }

                right_thumb_repeat_armed = false;
            } else if (right_thumb_repeating) {
                unregister_code(KC_SPC);
                right_thumb_repeating = false;
                right_thumb_last_tap = timer_read();
                right_thumb_repeat_armed = true;
                return false;
            }
            break;
    }

    return true;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
#ifndef INFORMAGIC_HAS_SHINE_STRIP
    // Swallow strip keys before accent handling can emit a pending accent.
    switch (keycode) {
        case UNDERGLOW_KEYCODE_RANGE:
        case RGB_SLD:
        case HSV_172_255_255:
        case HSV_86_255_128:
        case DISCO_TOGGLE:
            return false;
    }
#endif

    if (!process_neo2_character(keycode, record)) {
        return false;
    }

    if (process_long_thumb_enter(keycode, record)) {
        return false;
    }

    arm_thumb_space_repeat(keycode, record);

#ifdef INFORMAGIC_HAS_SHINE_STRIP
    /* Notify before downstream core RGB repaints, including consumed presets.
     * All reachable mode controls select static mode; none start an effect. */
    switch (keycode) {
        case RGB_SLD:
        case HSV_172_255_255:
        case HSV_86_255_128:
        case UG_TOGG:
        case UG_HUEU:
        case UG_HUED:
        case UG_VALU:
        case UG_VALD:
            invalidate_disco_frame();
            break;
    }
#endif

    switch (keycode) {
#ifdef INFORMAGIC_HAS_SHINE_STRIP
        case RGB_SLD:
            if (record->event.pressed) {
                rgblight_mode(1);
            }
            return false;

        case HSV_172_255_255:
            if (record->event.pressed) {
                rgblight_enable();
                rgblight_mode(1);
                rgblight_sethsv(172, 255, 255);
            }
            return false;

        case HSV_86_255_128:
            if (record->event.pressed) {
                rgblight_enable();
                rgblight_mode(1);
                rgblight_sethsv(86, 255, 128);
            }
            return false;

        case DISCO_TOGGLE:
            if (record->event.pressed) {
                disco_mode_enabled = !disco_mode_enabled;

                if (disco_mode_enabled) {
                    rgblight_enable_noeeprom();
                    rgblight_mode_noeeprom(RGBLIGHT_MODE_STATIC_LIGHT);
                } else {
                    rgblight_reload_from_eeprom();
                    set_layer_underglow(layer_state);
                }

                reset_disco_state();
            }
            return false;
#endif

        case BASE_TOGGLE:
            if (record->event.pressed) {
                layer_invert(DE_NORMAL);
            }
            return false;
    }

    return process_record_user_shifted(keycode, record);
}

bool process_record_user_shifted(uint16_t keycode, keyrecord_t *record) {
    uint8_t active_modifiers = get_mods();
    uint8_t shifted = active_modifiers & MODS_SHIFT;

    if (!record->event.pressed) {
        return true;
    }

    if (shifted) {
        clear_mods();
        send_keyboard_report();   /* release Shift/Ctrl/etc. in their own report before the Unicode sequence */

        switch (keycode) {
            case NEO2_1:     send_unicode_string("°"); break;
            case NEO2_2:     send_unicode_string("§"); break;
            case NEO2_3:     SEND_STRING("Life, the Universe, and Everything.\n"); break;
            case NEO2_4:     send_unicode_string("»"); break;
            case NEO2_5:     send_unicode_string("«"); break;
            case NEO2_6:     SEND_STRING("$"); break;
            case NEO2_7:     send_unicode_string("€"); break;
            case NEO2_8:     send_unicode_string("„"); break;
            case NEO2_9:     send_unicode_string("“"); break;
            case NEO2_0:     send_unicode_string("”"); break;
            case NEO2_MINUS: send_unicode_string("—"); break;
            case NEO2_COMMA: send_unicode_string("–"); break;
            case NEO2_DOT:   send_unicode_string("•"); break;
            default:
                set_mods(active_modifiers);
                return true;
        }

        set_mods(active_modifiers);
        return false;
    }

    switch (keycode) {
        case NEO2_1:     SEND_STRING(SS_TAP(X_1));    break;
        case NEO2_2:     SEND_STRING(SS_TAP(X_2));    break;
        case NEO2_3:     SEND_STRING(SS_TAP(X_3));    break;
        case NEO2_4:     SEND_STRING(SS_TAP(X_4));    break;
        case NEO2_5:     SEND_STRING(SS_TAP(X_5));    break;
        case NEO2_6:     SEND_STRING(SS_TAP(X_6));    break;
        case NEO2_7:     SEND_STRING(SS_TAP(X_7));    break;
        case NEO2_8:     SEND_STRING(SS_TAP(X_8));    break;
        case NEO2_9:     SEND_STRING(SS_TAP(X_9));    break;
        case NEO2_0:     SEND_STRING(SS_TAP(X_0));    break;
        case NEO2_MINUS: SEND_STRING(SS_TAP(X_MINS)); break;
        case NEO2_COMMA: SEND_STRING(SS_TAP(X_COMMA)); break;
        case NEO2_DOT:   SEND_STRING(SS_TAP(X_DOT));   break;
        default:
            return true;
    }

    return false;
}

layer_state_t layer_state_set_user(layer_state_t state) {
    state = update_tri_layer_state(
        state,
        NEO2_LAYER_3,
        NEO2_LAYER_4,
        NEO2_LAYER_6
    );

    update_status_leds(state);
#ifdef INFORMAGIC_HAS_SHINE_STRIP
    set_layer_underglow(state);
#endif

#ifdef CONSOLE_ENABLE
    uprintf("LAYER:%s\n", layer_name(get_highest_layer(state | default_layer_state)));
#endif

    return state;
}

void keyboard_post_init_user(void) {
    update_status_leds(layer_state);
#ifdef INFORMAGIC_HAS_SHINE_STRIP
    set_layer_underglow(layer_state);
#endif
}

#ifdef INFORMAGIC_HAS_SHINE_STRIP
void matrix_init_user(void) {
    animation_timer = timer_read();
}

void suspend_power_down_user(void) {
    set_disco_suspended(true);
}

void suspend_wakeup_init_user(void) {
    set_disco_suspended(false);
}

void matrix_scan_user(void) {
    decrease_brightness();
}
#endif

void unicode_input_mode_set_user(uint8_t input_mode) {
    (void)input_mode;
    update_status_leds(layer_state);
#ifdef INFORMAGIC_HAS_SHINE_STRIP
    set_layer_underglow(layer_state);
#endif
}

static bool process_long_thumb_enter(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed || record->tap.count == 0) {
        return false;
    }

    uint8_t opposite_shift = 0;

    switch (keycode) {
        case THUMB_SPACE_LEFT:
            opposite_shift = MOD_BIT(KC_RSFT);
            break;

        case THUMB_SPACE_RIGHT:
            opposite_shift = MOD_BIT(KC_LSFT);
            break;

        default:
            return false;
    }

    uint8_t saved_mods = get_mods();

    if (!(saved_mods & opposite_shift)) {
        return false;
    }

    del_mods(MOD_MASK_SHIFT);
    send_keyboard_report();
    tap_code(KC_ENT);
    set_mods(saved_mods);
    send_keyboard_report();

    return true;
}

static void arm_thumb_space_repeat(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed || record->tap.count == 0) {
        return;
    }

    switch (keycode) {
        case THUMB_SPACE_LEFT:
            left_thumb_last_tap = timer_read();
            left_thumb_repeat_armed = true;
            break;

        case THUMB_SPACE_RIGHT:
            right_thumb_last_tap = timer_read();
            right_thumb_repeat_armed = true;
            break;
    }
}

static void update_status_leds(layer_state_t state) {
    uint8_t layer = get_highest_layer(state | default_layer_state);

    ergodox_board_led_off();
    ergodox_right_led_1_off(); /* red */
    ergodox_right_led_2_off(); /* blue */
    ergodox_right_led_3_off(); /* green */

    switch (layer) {
        case NEO2_LAYER_1_AND_2:
            if (get_unicode_input_mode() == UNICODE_MODE_LINUX) {
                ergodox_right_led_3_on(); /* green */
            } else if (get_unicode_input_mode() == UNICODE_MODE_WINCOMPOSE) {
                ergodox_right_led_1_on(); /* red */
            }
            break;

        case NEO2_LAYER_3:
            ergodox_right_led_1_on(); /* red */
            break;

        case NEO2_LAYER_4:
            ergodox_right_led_2_on(); /* blue */
            break;

        case NEO2_LAYER_5:
            ergodox_right_led_3_on(); /* green */
            break;

        case NEO2_LAYER_6:
            ergodox_right_led_1_on(); /* red */
            ergodox_right_led_3_on(); /* green */
            break;

        case DE_NORMAL:
            ergodox_right_led_1_on(); /* red */
            ergodox_right_led_2_on(); /* blue */
            break;

        case FKEYS:
            ergodox_right_led_2_on(); /* blue */
            ergodox_right_led_3_on(); /* green */
            break;
    }
}

#ifdef INFORMAGIC_HAS_SHINE_STRIP
static void set_layer_underglow(layer_state_t state) {
    if (disco_mode_enabled) {
        return;
    }

    uint8_t layer = get_highest_layer(state | default_layer_state);

    rgblight_enable_noeeprom();
    rgblight_mode_noeeprom(RGBLIGHT_MODE_STATIC_LIGHT);

    switch (layer) {
        case NEO2_LAYER_1_AND_2:
            rgblight_sethsv_noeeprom(170, 255, 96);  // blue
            break;

        case NEO2_LAYER_3:
            rgblight_sethsv_noeeprom(0, 255, 96);    // red
            break;

        case NEO2_LAYER_4:
            rgblight_sethsv_noeeprom(86, 255, 96);   // green
            break;

        case NEO2_LAYER_5:
            rgblight_sethsv_noeeprom(43, 255, 96);   // yellow
            break;

        case NEO2_LAYER_6:
            rgblight_sethsv_noeeprom(191, 255, 96);  // cyan
            break;

        case DE_NORMAL:
            rgblight_sethsv_noeeprom(0, 0, 96);      // white
            break;

        case FKEYS:
            rgblight_sethsv_noeeprom(213, 255, 96);  // violet
            break;
    }
}
#endif
