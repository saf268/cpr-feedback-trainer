/*if initializtion works, the test will repeatedly read the distance
 * in mm. Set breakpoint on the nop instruction to look at read status and distance.
 *
 */

#include "trainer_tests.h"
#include "tof.h"

volatile bool tof_test_sensor_ok = 0;
volatile bool tof_test_reading_ok = 0;
volatile uint16_t tof_test_distance_mm = 0;

static int get_distance(void){
	uint16_t distance_mm;
	if(tof_read_mm(&distance_mm)==0){
		return -1; //sensor read failed
	}
	return distance_mm;
}


void tof_test(void){
	tof_test_sensor_ok = tof_init();
	if(tof_test_sensor_ok == 0){
		return; //sensor failed
	}

	while(1){
		int distance = get_distance();
		if (distance ==-1){
			tof_test_reading_ok = 0;
		}else{
			tof_test_distance_mm = distance;
			tof_test_reading_ok = 1;
		}
		//breakpoint
		__asm volatile("nop");
	}
}
