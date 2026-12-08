/* initializes the LCD and displays 3140 so each digit
 * position can be checked without running the full trainer.
 */

#include "trainer_tests.h"
#include "lcd.h"

void lcd_test(void){
	init_lcd();
	displayDigit(1,3);
	displayDigit(2,1);
	displayDigit(3,4);
	displayDigit(4,0);
}
