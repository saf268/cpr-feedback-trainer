/*
 * Copyright 2016-2026 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file    timer.c
 * @brief   Application entry point.
 */

/* The PIT gives 1 ms tick that the main loop will use
 * to be able to timestamp the compressions. The green LED
 * will flash 110 times per minute as a guideline. Each push will
 * trigger the red LED too. Each flash lasts 80 ms.
 * timer_stop() stop the PIT and turns off both LEDs at the end of a round.
 */

#include "timer.h"
#include "feedback.h"
#include "MKL46Z4.h"
#include "fsl_clock.h"

#define TICKS_PER_SECOND 1000u
#define TICKS_PER_MINUTE 60000u
#define TARGET_CPM 110u
#define FLASH_LENGTH_MS 80u

static volatile uint32_t elapsed_ms;
static volatile uint32_t beat_phase;
static volatile uint32_t red_remaining_ms;
#define RED_LED_MASK (1u << 29)
static volatile uint32_t flash_remaining_ms;

void timer_init(void)
{
    SIM->SCGC6 |= SIM_SCGC6_PIT_MASK;
    PIT->MCR &= ~PIT_MCR_MDIS_MASK;
    PIT->CHANNEL[0].TCTRL = 0;
    PIT->CHANNEL[0].LDVAL = CLOCK_GetFreq(kCLOCK_BusClk) / TICKS_PER_SECOND - 1u;
    PIT->CHANNEL[0].TFLG = PIT_TFLG_TIF_MASK;

    SIM->SCGC5 |= SIM_SCGC5_PORTE_MASK;
    PORTE->PCR[29] = PORT_PCR_MUX(1);
    GPIOE->PSOR = RED_LED_MASK;
    GPIOE->PDDR |= RED_LED_MASK;
    red_remaining_ms = 0;

    elapsed_ms = 0;
    beat_phase = 0;
    flash_remaining_ms = FLASH_LENGTH_MS;
    feedback_led_on();

    NVIC_ClearPendingIRQ(PIT_IRQn);
    NVIC_EnableIRQ(PIT_IRQn);
    PIT->CHANNEL[0].TCTRL = PIT_TCTRL_TIE_MASK | PIT_TCTRL_TEN_MASK;
}

uint32_t timer_now_ms(void)
{
    return elapsed_ms;
}

void timer_flash_compression(void){
	red_remaining_ms = FLASH_LENGTH_MS;
	GPIOE->PCOR = RED_LED_MASK;
}

int timer_cue_active(void){
	return beat_phase < FLASH_LENGTH_MS *TARGET_CPM;
}

uint32_t timer_beat_error_ms(void){
	uint32_t phase = beat_phase;
	uint32_t until_next = TICKS_PER_MINUTE - phase;
	if(until_next < phase){
		phase = until_next;
	}
	return(phase + TARGET_CPM / 2u) / TARGET_CPM;
}

void PIT_IRQHandler(void)
{
    if ((PIT->CHANNEL[0].TFLG & PIT_TFLG_TIF_MASK) == 0u) {
        return;
    }
    PIT->CHANNEL[0].TFLG = PIT_TFLG_TIF_MASK;
    elapsed_ms++;

    if (red_remaining_ms > 0u) {
        red_remaining_ms--;
        if (red_remaining_ms == 0u) {
            GPIOE->PSOR = RED_LED_MASK;
        }
    }


    if (flash_remaining_ms > 0u) {
        flash_remaining_ms--;
        if (flash_remaining_ms == 0u) {
        	feedback_led_off();
        }
    }


    /* Carry the remainder so beat intervals alternate between 545 and 546 ms. */
    beat_phase += TARGET_CPM;
    if (beat_phase >= TICKS_PER_MINUTE) {
        beat_phase -= TICKS_PER_MINUTE;
        flash_remaining_ms = FLASH_LENGTH_MS;
        feedback_led_on();
    }
}

void timer_stop(void){
	NVIC_DisableIRQ(PIT_IRQn);
	PIT->CHANNEL[0].TCTRL = 0;
	PIT->CHANNEL[0].TFLG = PIT_TFLG_TIF_MASK;
	NVIC_ClearPendingIRQ(PIT_IRQn);

	feedback_led_off();
	GPIOE->PSOR = RED_LED_MASK;

}
