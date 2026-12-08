/*
 * depth.h
 *
 *  Created on: Dec 2, 2026
 *      Author: forte
 */


#ifndef DEPTH_H_
#define DEPTH_H_

#include <stdbool.h>
#include <stdint.h>

//measure + save resting distance
bool depth_set_rest(void);

//current compression depth in mm
bool depth_update(int16_t *depth_mm);

#endif /* DEPTH_H_ */
