/* once startes, depth_set_rest() averages 16 readings with the platform fully released
 * to initialize the resting gap. Calibration will fail if it doesn't collect enough readings.
 * depth_update() subtracts the current gap from the resting gap. A positive depth means it
 * has moved towards the sensor. The function returns false if the resting gap is unavailable or if it fails.
 *
 */
#include "depth.h"
#include "tof.h"

#define REST_SAMPLES 16 // num readings used to calculate start position
#define REST_MAX_ATTEMPTS 5000 // max attempts before time out

static uint16_t rest_mm = 0; // starting height measured when START is pressed
static bool rest_set = false; // flags whether depth_set_rest() has returned true yet

/* Measures starting height by averaging `REST_SAMPLES` readings */
bool depth_set_rest(void) {
	uint32_t sum = 0;
	uint8_t  count = 0;
	uint32_t attempts = 0;
	uint16_t mm;

	rest_set = false;

	while (count < REST_SAMPLES) {
		if (++attempts > REST_MAX_ATTEMPTS) {
			return false; // time out
		}
		// cumulative sum
		if (tof_read_mm(&mm)) {
			sum += mm;
			count++;
		}
	}

	rest_mm  = (uint16_t)((sum + REST_SAMPLES / 2) / REST_SAMPLES); // computes avg
	rest_set = true;
	return true;
}

/* Compute current depth using current sensor reading */
bool depth_update(int16_t *depth_mm) {
	uint16_t mm;

	if (!rest_set) return false;
	if (!tof_read_mm(&mm)) return false;

	// using signed int: neg value if hand lifts above starting height
	*depth_mm = (int16_t)((int32_t)rest_mm - (int32_t)mm);
	return true;
}
