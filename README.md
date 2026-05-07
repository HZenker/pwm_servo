### ESP-IDF version 5.5.3 
### generic program repository 
### demonstration of pwm for servo motors / using oszilloscope to compare the calculated duty length 
### additional : using C and C++ and RTTI elements for future code expansion ; using namespace std
### The program has not yet been fully migrated to C++ 11 or later

| Supported Targets | ESP32 | ESP32-C2 | ESP32-C3 | ESP32-C5 | ESP32-C6 | ESP32-C61 | ESP32-H2 | ESP32-P4 | ESP32-S2 | ESP32-S3 |
| ----testeted with | --X-- | -------- | -------- | -------- | -------- | --------- | -------- | -------- | -------- | -------- |

tested wit ESP32 WROOM-32 dual core

# _LEDC NAME: 'pwm_servo' _

(See the README.md file in the upper level 'examples' directory for more information about examples.)
This example shows how to control intensity of LEDs using selected SoC's on-board hardware LED PWM Controller module.
Together wirth GOOGL

## How to use example
Use this to evaluate a connected SG90 servo. Two types are used: 180° and 360° servos. 
// later, not yet , Additional DIO pins (see table) are also used to control WS2812 LEDs and a monochrome I2C OLED display later on.

### Hardware Required

* A development board with any Espressif SoC (e.g., ESP32-DevKitC, ESP-WROVER-KIT, etc.)
* A espressif JTAG debugger via openOCD
* a level shifter 3 <-> 5 VDC  (GPIO_NUM_23 to connect the servo)
* power source for 5VDC, wires
* servo motor SG90 180°, connectet to the 5 V side after the level shifter

Connect four LEDs to the following LEDC channels / individual GPIOs:

|                 | Channel 0 | Channel 1 | I2C SCL   | I2C SDA   |
| --------------- | --------- | --------- | --------- | --------- |
|  WROOM-32       | GPIO23    | GPIO05    | GPIO22    | GPIO21    |


### Configure the project

```
idf.py menuconfig
```

### Build and Flash

Build the project and flash it to the board, then run the monitor tool to view the serial output:

Run `idf.py -p PORT flash monitor` to build, flash and monitor the project.

(To exit the serial monitor, type ``Ctrl-]``.)

See the [Getting Started Guide](https://docs.espressif.com/projects/esp-idf/en/latest/get-started/index.html) for full steps to configure and use ESP-IDF to build projects.

## Example Output

Running this example, you will see the four LEDs' brightness change repeatedly in the following orders

see source code:
std::cout and ESP_LOGI(TAGS,...)

## Troubleshooting

* Programming fail

    * Hardware connection is not correct: run `idf.py -p PORT monitor`, and reboot your board to see if there are any output logs.
    * The baud rate for downloading is too high: lower your baud rate in the `menuconfig` menu, and try again.

For any technical queries, please open an [issue](https://github.com/espressif/esp-idf/issues) on GitHub. We will get back to you soon.
