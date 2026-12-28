#ifndef ARM_TRIAL_H
#define ARM_TRIAL_H
#include <stdint.h>

/* Front view: hub on the left, target on the right. Guesses for this trial.
   Wiring can be corrected without touching the glyphs or animation. */
#ifndef ARM_ZERO_AT_TARGET
#define ARM_ZERO_AT_TARGET  1
#endif
#ifndef ARM_ZERO_AT_TOP
#define ARM_ZERO_AT_TOP     1
#endif
#ifndef ARM_SNAKE
#define ARM_SNAKE           1
#endif

/* 0 = show every icon for 1 s in scene 3 on one board.
   1..5 = fixed position clockwise from top. No CAN synchronization. */
#ifndef TRIAL_POSITION
#define TRIAL_POSITION      0
#endif
#ifndef TRIAL_PHOTO_MS
#define TRIAL_PHOTO_MS      10000u
#endif
#define TRIAL_PERIOD_MS     (TRIAL_PHOTO_MS + 20000u)

#if TRIAL_POSITION < 0 || TRIAL_POSITION > 5
#error "TRIAL_POSITION must be in 0..5"
#endif
#if TRIAL_PHOTO_MS > 45000u || TRIAL_PHOTO_MS < 0 || (TRIAL_PHOTO_MS % 50u)
#error "Use a photo duration in 50 ms increments, 0..45000"
#endif
#if ((ARM_SNAKE & ~1) || (ARM_ZERO_AT_TOP & ~1) || (ARM_ZERO_AT_TARGET & ~1))
#error "Wiring flags must be zero or one"
#endif

uint16_t arm_index(uint8_t x, uint8_t y);
void trial_tick_ms(uint16_t time_ms);
#endif
