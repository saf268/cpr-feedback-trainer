
#ifndef DEPTH_H
#define DEPTH_H

#include <stdint.h>
#include <stdbool.h>

bool     depth_set_rest(void);
bool     depth_update(int16_t *depth_mm);

#endif
