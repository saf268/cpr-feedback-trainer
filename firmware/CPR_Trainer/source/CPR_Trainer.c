/*
 * Copyright 2016-2026 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*Once starts, the trainer will measure the resting gap between the
 * sensor and the platform. Then it will sample the compression depth
 * and detect each push and track the deepest point of each.
 * The green LED gives a pacing guide. When started, the LCD will show
 * whether the push reached 50 mm and a timing score based on the interval
 * between each press start. Intervals from 500 to 600 ms will be given 100
 * points. After 30 compressions, the trainer stops the timer and shows
 * the average of the 29 timing scores on the LCD.
 */

#include <stdint.h>

#include "board.h"
#include "clock_config.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "fsl_debug_console.h"

#include "depth.h"
#include "feedback.h"
#include "lcd.h"
#include "push_detector.h"
#include "timer.h"
#include "tof.h"

#define SAMPLE_PERIOD_MS 25u
#define MIN_INTERVAL_MS 500u //120 permin
#define MAX_INTERVAL_MS 600u //100 permin
#define ZERO_SCORE_MS 150u
#define TARGET_DEPTH_MM 50
#define ROUND_PUSH_COUNT 30

// Watch these in MCUXpresso Global Variables.
volatile int startup_status = 0;
volatile int depth_mm = 0;
volatile int push_count = 0;
volatile int rate_cpm = 0;
volatile int last_peak_mm = 0;
volatile int depth_target_met = 0;
volatile uint32_t down_ms = 0;
volatile uint32_t up_ms = 0;
volatile uint32_t timing_error_ms = 0;
volatile int timing_score = 0;

int main(void)
{
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitBootPeripherals();

#ifndef BOARD_INIT_DEBUG_CONSOLE_PERIPHERAL
    BOARD_InitDebugConsole();
#endif

    feedback_init();

    if (tof_init() == 0) {
        startup_status = -1;  // Sensor initialization failed.
        while (1) {
        }
    }

    // Keep the foam fully released while the sensor measures the resting gap.
    if (depth_set_rest() == 0) {
        startup_status = -2;  // Resting calibration failed.
        while (1) {
        }
    }

    reset_push_detector();
    timer_init();
    startup_status = 1;

    uint32_t score_total = 0;
    uint32_t scored_push_count = 0;

    int tracking_push = 0;
    int peak_mm = 0;
    uint32_t start_ms = 0;
    uint32_t peak_ms = 0;

    uint32_t previous_push_start_ms = 0;
    int have_previous_push = 0;
    int push_score_valid = 0;

    int cue_was_on = 0;
    uint32_t last_sample_start_ms = timer_now_ms();

    while (1) {
        // Flash the LCD colon with the green pacing LED.
        int cue_on = timer_cue_active();
        if (cue_on != cue_was_on) {
            if (cue_on == 1) {
                displayColon();
            } else {
                clearColon();
            }
            cue_was_on = cue_on;
        }

        // The PIT interrupt keeps time. The main loop handles sensor reads.
        uint32_t current_ms = timer_now_ms();
        if (current_ms - last_sample_start_ms < SAMPLE_PERIOD_MS) {
            continue;
        }
        last_sample_start_ms = current_ms;

        int16_t sample_depth_mm;
        if (depth_update(&sample_depth_mm) == 0) {
            continue;
        }

        uint32_t now_ms = timer_now_ms();
        depth_mm = sample_depth_mm;

        if (push_started(sample_depth_mm, now_ms) == 1) {
            // Flash red for every detected push, even the first one.
            timer_flash_compression();

            tracking_push = 1;
            start_ms = now_ms;
            peak_ms = now_ms;
            peak_mm = sample_depth_mm;
            rate_cpm = get_push_rate();

            // Score the time between this push start and the previous one.
            push_score_valid = have_previous_push;
            if (push_score_valid == 1) {
                uint32_t interval_ms = now_ms - previous_push_start_ms;

                if (interval_ms < MIN_INTERVAL_MS) {
                    timing_error_ms = MIN_INTERVAL_MS - interval_ms;  // Too fast
                } else if (interval_ms > MAX_INTERVAL_MS) {
                    timing_error_ms = interval_ms - MAX_INTERVAL_MS;  // Too slow
                } else {
                    timing_error_ms = 0;  // 500–600 ms earns full credit
                }
            }

            previous_push_start_ms = now_ms;
            have_previous_push = 1;
        }

        if (tracking_push == 1 && sample_depth_mm > peak_mm) {
            peak_mm = sample_depth_mm;
            peak_ms = now_ms;
        }

        if (push_released(sample_depth_mm) == 1) {
            tracking_push = 0;
            last_peak_mm = peak_mm;
            depth_target_met = (peak_mm >= TARGET_DEPTH_MM);
            down_ms = peak_ms - start_ms;
            up_ms = now_ms - peak_ms;
            push_count = get_push_count();

            if (push_score_valid == 1) {
                uint32_t error_ms = timing_error_ms;
                timing_score = 0;

                if (error_ms < ZERO_SCORE_MS) {
                    timing_score = 100u - (error_ms * 100u / ZERO_SCORE_MS);
                }

                score_total += timing_score;
                scored_push_count++;
                feedback_show_rate((uint16_t)timing_score);
            }

            displayDigit(1, depth_target_met);

            if (push_count >= ROUND_PUSH_COUNT) {
                break;
            }
        }  // End of push release
    }  // End of main sampling loop
    timer_stop();
    clearColon();

    uint16_t final_score = 0;
    if (scored_push_count > 0) {
        final_score = (uint16_t)(score_total / scored_push_count);
    }
    feedback_show_rate(final_score);

    while (1) {
        // Hold the round average until the board is reset.
    }
}
