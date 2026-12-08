# ece3140-cpr-trainer

## ECE 3140 Final Project -- CPR Feedback Trainer :P

We are building a CPR practice trainer using the FRDM-KL46Z and a VL53L0X time-of-flight sensor. The sensor measures how far the practice cube moves during each push. The board uses those readings to calculate the compression depth and rate and give feedback through the LCD and LED.

## Hardware and Wiring :)

The VL53L0X goes below the foam platform and faces upwards in the hollowed out center. Pressing down decreases the gap between the platform and the sensor.

|FRDM_KL46Z  | VL53L0X Board | Connection |
| --- | --- | --- |
| J3 P3V3 | Supply Input | 3.3 V |
| J3 GND | GND | GND |
| J2 D15 | SCL | I^2C Clock |
| J2 D14 | SDA | I^2C Data |

## Build and Run ;)
1) Clone the repository and open MCUXpresso IDE.
2) Go to **File -> IMport -> General -> Existing Projects into Workspace**. Select `firmware/CPR_Trainer` and import the project.
3) Select the imported project and choose **Build Project**.
4) Connect the FRDM-KL46Z through the OpenSDA USB port.
5) Keep the foam fully released during startup. The board averages 16 valid sensor readings to initialize the resting gap.
6) Once the colon in the middle of the LCD starts blinking, press and release the platform 30 times. The LCD will show the final average after the last push.

## Reading the Feedback :|

| Indicator | Meaning |
| --- | --- |
| Green LED and LCD colon | Flashes at 110 beats per minute to provide a pacing guideline. It is ready to go. |
| Red LED | Flashes when the board detcts a compression. |
| Leftmost LCD Digit | After each release, 1 means the push reached a peak depth of at least 50 mm. A 0 means it was too shallow. |
| Right Three Digits | Show the timing score for the most recent push. The first score shows after the second push. |
| LCD After 30 Compressions | Shows the average timing score for the round. |

Example: a display of "1100" means you hit the depth target and earned full credit for perfect timing. 

## Detection and Scoring :D

The main loop schedules a sensor reading every 25 ms. Then it calculates the compression depth by subtracting the current gap from the initialized resting gap. A push starts when te depth reach 15 mm. We track the deepest point of the push and count one completed compression when the platform return to 10mm or less. Holding the foam down will only show one push when released. 

The PIT (periodic interrupt timer) gives a 1 ms clock. We use this clock to time the LED flashes and record when each push starts. The timing score comes from the interval between consecutive push starts, shown by the red flashes. The green flash gives the user a guideline pace. 

Any interval from 500 to 600 ms will give 100 points. This corresponds to 100-120 compressions per minute. Any interval at least 150 ms outside the 500-600 ms window will earn zero points. 

The first push gives the initial time. Therefore, a round of 30 compressions gives 29 scored intervals. The final display shows the average of those 29 scores. 

## Code Structure :O
| Source File | Purpose | 
| --- | --- |
| CPR_Trainer.c | Runs the practice round, tracks peak depth, scores each interval, displays final average. |
| i2c.c | Handles I^2C communication between board and sensor. |
| tof.c | Initializes the VL53L0X and reads the distance measurements. |
| depth.c | Initializes the resting gap and converts each valid reading into compression depth. |
| push_detector.c | Detects push starts and releases, counts completed pushes, calculates compression rate. |
| timer.c | Configures the PIT interrupt, maintains elapsed time, controls LED flash timing. |
| feedback.c and lcd.c | Drive feedback hardware and writes values to LCD. |
| lcd_test.c and tof_test.c | Test the LCD and raw sensor readings. |

## Testing and Debugging :^

The LCD test displays **3140**, showing each digit position and different value. 
If the pacing does not work, look at startup_status. 
0 : Startup is still in progress
-1 : Sensor initialization failed. 
-2 : Firmware did not collect enough valid resting measurments during intialization phase. 
1 : Everything completed. 

## Resources :\
We adapted the VL53L0X initialization and ranging routines from [Pololu’s VL53L0X driver](https://github.com/pololu/vl53l0x-arduino) to work with our FRDM-KL46Z I²C interface


