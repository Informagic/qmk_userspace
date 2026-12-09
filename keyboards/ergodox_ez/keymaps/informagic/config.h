/*
  Set any config.h overrides for your specific keymap here.
  See config.h options at https://docs.qmk.fm/#/config_options?id=the-configh-file
*/
// #define ORYX_CONFIGURATOR saves space in the firmware
#define COMBO_TERM 250

#define USB_SUSPEND_WAKEUP_DELAY 0
#define FIRMWARE_VERSION u8"ODEQ9/eDDgx"
// #define RAW_USAGE_PAGE 0xFF60 saves space in the firmware (Oryx-related)
// #define RAW_USAGE_ID 0x61 saves space in the firmware (Oryx-related)
#define LAYER_STATE_8BIT
#define COMBO_COUNT 1

#if defined(KEYBOARD_ergodox_ez_shine) && defined(RGBLIGHT_ENABLE)
#    define INFORMAGIC_HAS_SHINE_STRIP
#endif

#define ERGODOX_LED_30

#define UNICODE_SELECTED_MODES UNICODE_MODE_LINUX, UNICODE_MODE_WINCOMPOSE
#define UNICODE_KEY_LNX  LCTL(LSFT(KC_U))

#define USER_PRINT

#ifdef DEBOUNCE
#    undef DEBOUNCE
#endif
#define DEBOUNCE 12
