/*
 * feedback.h
 *
 *  Created on: Dec 2, 2026
 *      Author: forte
 */

//*person 3*: use for button, lcd, leds, timer
#include <stdint.h>

#define FEEDBACK_START_BUTTON (1u<< 3u)
#define FEEDBACK_RESET_BUTTON (1u<< 12)

void feedback_init(void);
void feedback_led_on(void);
void feedback_led_off(void);
uint32_t feedback_buttons_pressed(void);


#ifndef FEEDBACK_H_
#define FEEDBACK_H_

void feedback_show_rate(uint16_t cpm);

#endif /* FEEDBACK_H_ */
