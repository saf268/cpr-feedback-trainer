/*
 * feedback.c
 *
 *  Created on: Dec 2, 2026
 *      Author: forte
 */

/* feedback_init() configures PTD5 as an active-low GPIO output,
 * starts the green LED off and initializes the LCD to 0000. The timer
 * calls the feedback_led_on() and feedback_led_off() to flash the colon.
 * feedback_show_rat() writes a number as four digits (limited to 9999). The
 * main loop will use it to display each timing score and the final round average.
 */

#include "feedback.h"
#include "MKL46Z4.h"
#include "lcd.h"

#define PACE_LED_MASK (1u<< 5)

void feedback_init(void) {
	//Configure PTD5 as a GPIO output. The LED is active low
	SIM->SCGC5 |= SIM_SCGC5_PORTD_MASK;
	PORTD->PCR[5] = PORT_PCR_MUX(1);
	GPIOD->PSOR = PACE_LED_MASK; //START LED OFF
	GPIOD->PDDR |= PACE_LED_MASK;

	init_lcd();
	feedback_show_rate(0);
}

void feedback_led_on(void) {
	GPIOD->PCOR = PACE_LED_MASK;
}

void feedback_led_off(void) {
	GPIOD->PSOR = PACE_LED_MASK;
}

void feedback_show_rate(uint16_t cpm) {

	displayDigit(1, cpm/1000u);
	displayDigit(2, (cpm / 100u) % 10u);
	displayDigit(3, (cpm / 10u) % 10u);
	displayDigit(4, cpm % 10u);
}

//enable clock, turn on led ( which is connected to port d)
/*
void feedback_led_on(void){
	SIM->SCGC5 |= SIM_SCGC5_PORTD_MASK; //enable clock for port d
	PORTD->PCR[5] = PORT_PCR_MUX(1); //use pin D5 as gpio pin
	GPIOD->PCOR = (1u << 5); //set output value of gpio to 0 (it is active low so this turns it on)
	GPIOD->PDDR |= (1u << 5);  //make pin d5 output
}
*/

//hello



