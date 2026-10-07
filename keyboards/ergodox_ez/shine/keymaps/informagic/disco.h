#ifndef DISCO_H
#define DISCO_H

#include QMK_KEYBOARD_H

struct disco_state {
    uint8_t led_hue;
    uint8_t animation_progress;
    uint8_t animation_center_index;
    uint8_t num_keys_held_down;
};

extern bool disco_mode_enabled;
extern uint16_t animation_timer;
extern struct disco_state disco_left;
extern struct disco_state disco_right;

#define DIST(a, b) \
    ((a) > (b) ? (a) - (b) : (b) - (a))

#define CUBIC_EASE(x) \
    ((uint32_t)(x) * (x) * (x) / 255 / 255)

#define DISCO_LED_VALUE(                                      \
    animation_progress,                                      \
    led_index,                                               \
    animation_center_index                                   \
) (                                                          \
    CUBIC_EASE(animation_progress) *                          \
    5 / (5 + DIST(led_index, animation_center_index))        \
)

void check_disco_mode(
    uint16_t keycode,
    keyrecord_t *record
);

void decrease_brightness(void);

#endif
