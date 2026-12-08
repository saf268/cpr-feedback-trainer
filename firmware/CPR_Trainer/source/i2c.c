/* i2c_init() configures I2C1 with D14 as SDA(data) and D15 as SCL(clock).
 * i2c_write() sends bytes
 * i2c_write_read() lets the sensor driver write a register address
 *
 */
#include "MKL46Z4.h"
#include "i2c.h"

void i2c_init(void) {
	// enable clock to I2C1 module and Port E
	SIM->SCGC4 |= SIM_SCGC4_I2C1_MASK;
	SIM->SCGC5 |= SIM_SCGC5_PORTE_MASK;

	// set pins 14 and 15 to be SCL and SDA
	PORTE->PCR[0] = PORT_PCR_MUX(6); //D14: SDA
	PORTE->PCR[1] = PORT_PCR_MUX(6); //D15: SCL

	// disable module while configuring timing
	I2C1->C1 = 0;

	// set timing to be 100 kHz
	I2C1->F = I2C_F_MULT(0) | I2C_F_ICR(0x1F);

	// enable module
	I2C1->C1 = I2C_C1_IICEN_MASK;
}

/* HELPER FUNCTIONS */

/* Wait until I2C has finished sending/receiving current byte */
static bool wait_done(void) {
	uint32_t n = 100000u; // timeout limit
	while (!(I2C1->S & I2C_S_IICIF_MASK)) {
		if (--n == 0) return false; // timed out
	}
	I2C1->S = I2C_S_IICIF_MASK; // clear the flag
	return true;
}

/* Wait until no conversation is happening on the bus */
static bool wait_bus_idle(void) {
	uint32_t n = 100000u;
	while (I2C1->S & I2C_S_BUSY_MASK) {
		if (--n == 0) return false;
	}
	return true;
}

/* Send a STOP and go back to idle */
static void stop(void) {
	I2C1->C1 &= ~(I2C_C1_MST_MASK | I2C_C1_TX_MASK | I2C_C1_TXAK_MASK);
}

/* Send one byte, return true if the device answered with ACK */
static bool send_byte(uint8_t b) {
	I2C1->D = b; // writing D starts sending the byte
	if (!wait_done()) return false;
	return (I2C1->S & I2C_S_RXAK_MASK) == 0; // RXAK = 0 means ACK
}

/* Send START + address with the write bit */
static bool start_write(uint8_t addr) {
	if (!wait_bus_idle()) return false;
	I2C1->C1 |= I2C_C1_TX_MASK; // transmit mode
	I2C1->C1 |= I2C_C1_MST_MASK; // becoming master generates a START
	return send_byte((uint8_t)(addr << 1));  // 7-bit address + 0 (write)
}

/* PUBLIC FUNCTIONS */

/* Sends `len` bytes over I2C, writes `data` into device at `addr` */
bool i2c_write(uint8_t addr, const uint8_t *data, uint8_t len) {
	bool is_ok = start_write(addr);
	for (uint8_t i = 0; is_ok && i < len; i++) {
		is_ok = send_byte(data[i]);
	}
	stop();
	return is_ok;
}

/* Writes `wdata` bytes to `addr` then reads `rlen` bytes into `rdata` */
bool i2c_write_read(uint8_t addr, const uint8_t *wdata, uint8_t wlen,
                    uint8_t *rdata, uint8_t rlen) {
	if (rlen == 0) return i2c_write(addr, wdata, wlen);

	// write
	bool is_ok = start_write(addr);
	for (uint8_t i = 0; is_ok && i < wlen; i++) {
		is_ok = send_byte(wdata[i]);
	}
	if (!is_ok) { stop(); return false; }

	// read
	I2C1->C1 |= I2C_C1_RSTA_MASK; // repeated START
	if (!send_byte((uint8_t)((addr << 1) | 1))) { // address + 1 (read)
		stop();
		return false;
	}

	I2C1->C1 &= ~I2C_C1_TX_MASK; // receive mode

	// NACK the last byte
	if (rlen == 1) I2C1->C1 |= I2C_C1_TXAK_MASK;
	else           I2C1->C1 &= ~I2C_C1_TXAK_MASK;

	(void)I2C1->D; // dummy read

	for (uint8_t i = 0; i < rlen; i++) {
		if (!wait_done()) { stop(); return false; }

		if (i == rlen - 1) {
			stop(); // last byte: STOP before reading D
		} else if (i == rlen - 2) {
			I2C1->C1 |= I2C_C1_TXAK_MASK; // next byte is the last: NACK it
		}
		rdata[i] = I2C1->D; // reading D also starts the next byte
	}
	return true;
}
