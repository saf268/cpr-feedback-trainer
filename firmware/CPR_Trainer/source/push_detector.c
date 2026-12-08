/*
 * push_detector.c
 *
 *  Created on: Dec 2, 2026
 *      Author: forte
 */


//objective: recognize one physical push from different depth readings, count one time, and figure out how fast the pushes are happening
/*example: if the sensors give readings of 0mm, 12mm, 45mm, 20mm, 2mm etc then we want to be able to figure out that at 20mm you are coming
 * up and at 2mm you have released.
 * This will then add one to the count. So, detector needs to be able to remember
 * between readings.
 */

/* how I will do this:
 * the timer interrupt from feedback will mark that it is time to check the sensor.
 * When the interrupt finishes, the processor resumes the main loop.
 * This main loop will call depth_sensor to get a new depth reading. Then it calls
 * this function on the same processor. This function will check the state saved in RAM.Either ready or push.
 * Check between pushes, so if it was the same number as we read before, it could still be coming back up and in the
 * same push. Then this function will return so that the processor can update the display. The pushing flag will stay in
 * RAM between calls.After one completed push, it will switch back to ready state.
 * When the push starts, we will subtract the previous start time from the new start time to give the rate.
 */

#include "push_detector.h"
static int pushing = 0; // 0=no push started (meaning it is ready), 1=push started
static int push_count = 0; //how many pushes the user has completed
static unsigned int last_start_ms = 0; //time from the prevoius push start, start at 0
static int have_last_start = 0; //boolean, have we started yet? 0=no 1=yes
static int push_rate = 0; //pushes per minute


//returns 0 or 1 if pushing has started or not
int push_started(int depth_mm, unsigned int now_ms){
	//if pushing is ready and if depth has moved down at least 10mm from rest
	if (pushing ==0 && depth_mm >= 15){
		pushing = 1;
		//if we have started previously, then start counting
		if(have_last_start ==1){
			unsigned int interval_ms = now_ms - last_start_ms; //get interval (time between each push)
			if(interval_ms > 0){
				push_rate = 60000u/interval_ms; //convert to push per minute
			}
		}
		last_start_ms = now_ms;
		have_last_start = 1;
		return 1; //shows a new push has been started
	}
	else{
		return 0; //shows that there has been no new push
	}
}

//returns 1 or 0 if pushing has released or not
int push_released(int depth_mm){
	//if pushing has been started and depth is less than 3mm
	if (pushing == 1 && depth_mm <= 10){
		pushing = 0;
		push_count++; //one push finished
		return 1; //release just happened
	}
	else{
		return 0; //shows that push has not been released
	}
}

//reset all numbers associated with push_detector()
void reset_push_detector(void){
	pushing = 0;
	push_count = 0;
	last_start_ms = 0;
	push_rate = 0;
	have_last_start = 0;
}

//update the push detector for feedback
void update_push_detector(int depth_mm, unsigned int now_ms){
	if(pushing == 0){
		push_started(depth_mm, now_ms);
	}
	else{
		push_released(depth_mm);
	}
}

int get_push_count(void){
	return push_count;
}

int get_push_rate(void){
	return push_rate;
}
