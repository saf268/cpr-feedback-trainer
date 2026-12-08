/*
 * Copyright 2016-2026 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file    timer.h
 * @brief   Application entry point.
 */

#ifndef CPR_TRAINER_TIMER_H
#define CPR_TRAINER_TIMER_H

#include <stdint.h>

/* Call once after board clock setup and feedback_init(). Uses PIT channel 0. */
void timer_init(void);

/* Elapsed milliseconds since initialization. Wraps after about 49.7 days. */
uint32_t timer_now_ms(void);

#endif
