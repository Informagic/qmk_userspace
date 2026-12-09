#include "disco.h"

#ifdef INFORMAGIC_HAS_SHINE_STRIP
#include "rgblight_drivers.h"
#include "color.h"
#include <stdlib.h>
#include <string.h>

#define DISCO_FRAME_INTERVAL 20
#define DISCO_FADE_STEP 5
#define DISCO_RADIUS ((DISCO_WINDOW_LED_COUNT - 1) / 2)

#if DISCO_WINDOW_LED_COUNT < 1 || DISCO_WINDOW_LED_COUNT > 15 || !(DISCO_WINDOW_LED_COUNT & 1)
#    error "Disco window width must be odd and in [1,15]"
#endif
#if RGBLIGHT_LED_COUNT != 30 || MATRIX_ROWS != 14 || MATRIX_COLS != 6 || !defined(ERGODOX_LED_30)
#    error "Disco requires the 14x6, 30-logical-LED ErgoDox Shine configuration"
#endif
#if defined(RGBLIGHT_LED_MAP) || defined(RGBLIGHT_LAYERS)
#    error "Disco batching requires identity mapping and no RGB layer overlays"
#endif
_Static_assert(MATRIX_COLS <= sizeof(matrix_row_t) * 8, "Physical bitmap too small");

/* Row is the center key. No queue, allocation, or eviction of neighboring fades. */
typedef struct {
    uint16_t fade_timer;
    uint8_t led_hue;
    uint8_t animation_progress;
    bool first_frame;
} disco_slot_t;

bool disco_mode_enabled = false;
uint16_t animation_timer = 0;
static uint16_t disco_frame_timer = 0;
static disco_slot_t disco_slots[MATRIX_ROWS];
static matrix_row_t disco_keys_down[MATRIX_ROWS];
static uint8_t disco_held[2]; /* rows 0..6 (left), then 7..13 (right) */
static rgb_t disco_frame[RGBLIGHT_LED_COUNT];
static rgb_t disco_submitted[RGBLIGHT_LED_COUNT];
static bool disco_dirty;
static bool disco_cache_valid;
static bool disco_rgb_enabled;
static bool disco_suspended;

static uint8_t disco_center(uint8_t row) {
    return row < 7 ? 30 - (row * 2 + 2) : (13 - row) * 2 + 1;
}

void invalidate_disco_frame(void) {
    disco_cache_valid = false;
    disco_dirty = true;
}

void set_disco_suspended(bool suspended) {
    if (disco_suspended == suspended) {
        return;
    }
    disco_suspended = suspended;
    disco_frame_timer = timer_read();
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        disco_slots[row].fade_timer = disco_frame_timer;
    }
    invalidate_disco_frame();
}

void reset_disco_state(void) {
    memset(disco_slots, 0, sizeof(disco_slots));
    memset(disco_held, 0, sizeof(disco_held));
    animation_timer = timer_read();
    disco_frame_timer = animation_timer;
    disco_rgb_enabled = rgblight_is_enabled() && !disco_suspended;
    invalidate_disco_frame();

    /* Synchronize already-held positions without inventing windows. */
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        disco_keys_down[row] = disco_mode_enabled ? matrix_get_row(row) : 0;
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            matrix_row_t mask = (matrix_row_t)1 << col;
            if ((disco_keys_down[row] & mask) && disco_held[row / 7] < UINT8_MAX) {
                disco_held[row / 7]++;
            }
        }
    }
}

void check_disco_mode(uint16_t keycode, keyrecord_t *record) {
    (void)keycode;
    if (!disco_mode_enabled || !IS_KEYEVENT(record->event) ||
        record->event.key.row >= MATRIX_ROWS || record->event.key.col >= MATRIX_COLS) {
        return;
    }

    uint8_t row = record->event.key.row;
    uint8_t half = row / 7;
    matrix_row_t mask = (matrix_row_t)1 << record->event.key.col;
    matrix_row_t *keys_down = &disco_keys_down[row];
    if (record->event.pressed) {
        if (*keys_down & mask) {
            return;
        }
        *keys_down |= mask;
        if (disco_held[half] < UINT8_MAX) {
            disco_held[half]++;
        }
        disco_slots[row].led_hue = rand() % 255;
        disco_slots[row].animation_progress = 255;
        disco_slots[row].first_frame = true;
        disco_slots[row].fade_timer = timer_read();
        disco_dirty = true;
    } else {
        if (!(*keys_down & mask)) {
            return;
        }
        *keys_down &= (matrix_row_t)~mask;
        if (disco_held[half] > 0) {
            disco_held[half]--;
        }
        if (disco_held[half] == 0) {
            /* A long hold must not leave a stale 16-bit fade timestamp. */
            for (uint8_t i = half * 7; i < half * 7 + 7; i++) {
                disco_slots[i].fade_timer = timer_read();
            }
        }
    }
}

static rgb_t disco_limit_rgb(uint16_t r, uint16_t g, uint16_t b) {
    const uint16_t ceiling = RGBLIGHT_LIMIT_VAL < 255 ? RGBLIGHT_LIMIT_VAL : 255;
    uint16_t peak = r > g ? r : g;
    if (b > peak) {
        peak = b;
    }
    if (peak > ceiling) {
        /* AVR int is 16 bits: promote BEFORE multiplying, even for safe sums. */
        r = (uint32_t)r * ceiling / peak;
        g = (uint32_t)g * ceiling / peak;
        b = (uint32_t)b * ceiling / peak;
    }
    return (rgb_t){r, g, b};
}

static void compose_disco_frame(void) {
    for (uint8_t led_index = 0; led_index < RGBLIGHT_LED_COUNT; led_index++) {
        uint16_t r = 0, g = 0, b = 0;
        uint8_t first_row = led_index < 15 ? 7 : 0;
        for (uint8_t row = first_row; row < first_row + 7; row++) {
            disco_slot_t *slot = &disco_slots[row];
            uint8_t center = disco_center(row);
            if (!slot->animation_progress || DIST(led_index, center) > DISCO_RADIUS) {
                continue;
            }
            uint16_t value = DISCO_LED_VALUE(slot->animation_progress, led_index, center);
            if (value > RGBLIGHT_LIMIT_VAL) {
                value = RGBLIGHT_LIMIT_VAL;
            }
            rgb_t rgb = hsv_to_rgb((hsv_t){slot->led_hue, 255, (uint8_t)value});
            r += rgb.r;
            g += rgb.g;
            b += rgb.b;
        }
        disco_frame[led_index] = disco_limit_rgb(r, g, b);
    }
}

/* Identity logical mapping is compile-time guarded above. The public clipping
 * range is checked at submission; never bypass an unexpected runtime mapping.
 * set_color only changes driver RAM, retaining its reversal/RGBW conversion.
 * rgblight_set owns the single normal flush and core enable/off handling. */
static bool submit_disco_frame(void) {
    if (rgblight_ranges.clipping_start_pos != 0 ||
        rgblight_ranges.clipping_num_leds != RGBLIGHT_LED_COUNT) {
        invalidate_disco_frame();
        return false;
    }
    if (!disco_cache_valid || memcmp(disco_frame, disco_submitted, sizeof(disco_frame))) {
        for (uint8_t i = 0; i < RGBLIGHT_LED_COUNT; i++) {
            rgb_t rgb = disco_frame[i];
            rgblight_driver.set_color(i, rgb.r, rgb.g, rgb.b);
        }
        rgblight_set();
        memcpy(disco_submitted, disco_frame, sizeof(disco_frame));
        disco_cache_valid = true;
    }
    return true;
}

void decrease_brightness(void) {
    if (!disco_mode_enabled) {
        return;
    }
    animation_timer = timer_read();
    bool enabled = rgblight_is_enabled() && !disco_suspended;
    if (enabled != disco_rgb_enabled) {
        disco_rgb_enabled = enabled;
        disco_frame_timer = animation_timer;
        invalidate_disco_frame();
    }
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        disco_slot_t *slot = &disco_slots[row];
        if (!enabled && slot->first_frame) {
            /* Off is a logical first display, never a hardware submission. */
            slot->first_frame = false;
            slot->fade_timer = animation_timer;
        }
        if (!slot->animation_progress || disco_held[row / 7] || slot->first_frame) {
            slot->fade_timer = animation_timer;
        } else if (timer_elapsed(slot->fade_timer) > DISCO_FRAME_INTERVAL) {
            slot->fade_timer = animation_timer;
            slot->animation_progress = slot->animation_progress > DISCO_FADE_STEP
                ? slot->animation_progress - DISCO_FADE_STEP : 0;
            disco_dirty = true;
        }
    }
    if (!enabled || !disco_dirty) {
        /* Keep scheduling fresh through idle/hold/off, including timer wraps. */
        disco_frame_timer = animation_timer;
        return;
    }
    if (timer_elapsed(disco_frame_timer) < DISCO_FRAME_INTERVAL) {
        return;
    }
    disco_frame_timer = animation_timer;
    compose_disco_frame();
    if (submit_disco_frame()) {
        disco_dirty = false;
        for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
            if (disco_slots[row].first_frame) {
                disco_slots[row].first_frame = false;
                disco_slots[row].fade_timer = animation_timer;
            }
        }
    }
}
#endif
