#ifndef I2C_H
#define I2C_H

#include <stdint.h>
#include <stdbool.h>

void i2c_init(void);
bool i2c_write(uint8_t addr, const uint8_t *data, uint8_t len);
bool i2c_write_read(uint8_t addr, const uint8_t *wdata, uint8_t wlen,
                    uint8_t *rdata, uint8_t rlen);

#endif
