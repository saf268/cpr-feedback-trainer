

#ifndef TOF_H_
#define TOF_H_

#include <stdbool.h>
#include <stdint.h>

bool tof_init(void);

bool tof_read_mm(uint16_t *mm);

#endif
