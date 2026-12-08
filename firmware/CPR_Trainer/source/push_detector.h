/*
 * push_detector.h
 *
 *  Created on: Dec 2, 2026
 *      Author: forte
 */



#ifndef PUSH_DETECTOR_H_
#define PUSH_DETECTOR_H_

int push_started(int depth_mm, unsigned int now_ms);
int push_released(int depth_mm);
int get_push_count(void);
int get_push_rate(void);
void reset_push_detector(void);
void update_push_detector(int depth_mm, unsigned int now_ms);

#endif /* PUSH_DETECTOR_H_ */
