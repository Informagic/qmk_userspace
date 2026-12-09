#ifndef DISCO_H
#define DISCO_H

#include QMK_KEYBOARD_H

#ifdef INFORMAGIC_HAS_SHINE_STRIP

/* Total width, not radius; this module targets the 30-LED ErgoDox Shine. */
#define DISCO_WINDOW_LED_COUNT 3

extern bool disco_mode_enabled;
extern uint16_t animation_timer;

#define DIST(a, b) ((a) > (b) ? (a) - (b) : (b) - (a))

#define CUBIC_EASE(x) \
    ((uint32_t)(x) * (x) * (x) / 255 / 255)

#define DISCO_LED_VALUE(animation_progress, led_index, animation_center_index) ( \
    CUBIC_EASE(animation_progress) * \
    5 / (5 + DIST(led_index, animation_center_index)) \
)

/* Reset animation/timers and synchronize held keys after a mode toggle. */
void reset_disco_state(void);

/* Observe physical events from pre_process_record_user, before early returns. */
void check_disco_mode(uint16_t keycode, keyrecord_t *record);
void decrease_brightness(void);

/* A control/sleep transition may repaint driver RAM outside our cache. */
void invalidate_disco_frame(void);
void set_disco_suspended(bool suspended);

#endif

#endif
