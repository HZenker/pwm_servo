/*  LEDC lib to control PWM servo motor movements
    under C and C++ conditions using C++17 -> 22

    to beginning of the program testing RTTI and application Informations
    generic program  demonstrator
*/
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include <driver/ledc.h>
#include "esp_err.h"
#include "esp_log.h"

/*C++ standard libraries*/
#include <string>
#include <iostream>
#include <memory>
#include <vector>
#include <algorithm>
#include <cxxabi.h>

/* GPIO and PWM configuration for the servo motor */
#define SERVO_PULSE_GPIO             GPIO_NUM_23   // GPIO connects to the PWM signal line
#define SERVO_TIMEBASE_RESOLUTION_HZ 1000000       // 1MHz, 1us per tick
//#define SERVO_TIMEBASE_PERIOD        20000         // 20000 ticks, 20ms 
#define SERVO_TIMEBASE_PERIOD        16670         // 20000 ticks, 20ms 

// Konstanten für 12-Bit-Betrieb
#define SERVO_MIN_DEGREE        0.0f
//#define SERVO_MAX_DEGREE        180.0f  //
#define SERVO_MAX_DEGREE        200.0f  //
#define SERVO_MIN_PULSEWIDTH_US 500.0f   // 0 Grad
//#define SERVO_MAX_PULSEWIDTH_US 2500.0f  // 180 Grad
#define SERVO_MAX_PULSEWIDTH_US 3000.0f

#define SERVO_PERIOD_US         20000.0f // 20ms bei 50Hz
#define SERVO_DUTY_RESOLUTION   4095     // 12-bit (2^12 - 1)  4096 -1 

using namespace std;
using std::cout;
using std::endl;
using std::string;
using std::shared_ptr;
using std::make_shared;

//pre definition of functions
static string demangle(const char* name);
void set_servo_angle_float(float angle);

#define TAGS "servo"
#define TAGL "LEDst"
/*
 * This callback function will be called when fade operation has ended
 * Use callback only if you are aware it is being called inside an ISR
 * Otherwise, you can use a semaphore to unblock tasks
 */
static IRAM_ATTR bool cb_ledc_fade_end_event(const ledc_cb_param_t *param, void *user_arg)
{
    BaseType_t taskAwoken = pdFALSE;

    if (param->event == LEDC_FADE_END_EVT) {
        SemaphoreHandle_t counting_sem = (SemaphoreHandle_t) user_arg;
        xSemaphoreGiveFromISR(counting_sem, &taskAwoken);
    }

    return (taskAwoken == pdTRUE);
}

extern "C" void app_main()
//void app_main(void)
{
    //int ch;
    cout << "RTTI" << endl << '\t';
    cout << "Type names of a few objects:" << endl << '\t';
    cout << "Type name of std::cout is: " << demangle(typeid(std::cout).name()) << endl << '\t';
    cout << "Type name of std::cin is: "  << demangle(typeid(std::cin).name()) << endl << '\t';
    cout << "Type of app_main is: " << demangle(typeid(app_main).name()) << endl << '\t';
    
    auto sum = [](int x, int y) -> int { return x + y; };
    cout << "Type name of a lambda function is: "  << demangle(typeid(sum).name()) << endl << endl;

    /*
     * Prepare and set configuration of timers
     * that will be used by LED Controller
     */
    // Configure PWM timer
    ledc_timer_config_t ledc_timer = {
        .speed_mode         = LEDC_LOW_SPEED_MODE, // Use Low-Speed mode (better stability)
        .duty_resolution    = LEDC_TIMER_12_BIT,   // 12-bit resolution -> 4096 levels
        .timer_num          = LEDC_TIMER_0,        // Timer 0 for PWM
        //.freq_hz            = 50,                  // pulse frequency -> 50 Hz for SG90
        .freq_hz            = 70,                  // pulse frequency -> 50 Hz for SG90
        .clk_cfg            = LEDC_AUTO_CLK,       // Auto select clock source
        .deconfigure = false,                      // Don't de-configure the timer
    };
    ledc_timer_config(&ledc_timer);

    // Configure PWM channel
    ledc_channel_config_t ledc_channel = {
        .gpio_num           = SERVO_PULSE_GPIO,     // GPIO pin for output
        .speed_mode         = LEDC_LOW_SPEED_MODE, 
        .channel            = LEDC_CHANNEL_0,
        .timer_sel          = LEDC_TIMER_0,
        .duty               = 0,                    // Start with 0 duty cycle
        .hpoint             = 0,
        //.intr_type         = LEDC_INTR_FADE_END,       /*!< Enable LEDC interrupt ,    // No interrupts needed*/
        .sleep_mode        = LEDC_SLEEP_MODE_KEEP_ALIVE, // No special behavior in sleep mode                        
    };
    ledc_channel_config(&ledc_channel);
    uint32_t u_frequency = ledc_get_freq(LEDC_LOW_SPEED_MODE, LEDC_TIMER_0);
    ESP_LOGI(TAGS, "Frequency: %d [Hz]\n", u_frequency);

    ledc_fade_func_install(0);

    float angle = 0.0f;
    
    uint16_t count{0};
    do {
        cout << "Press Enter to start servo movement demonstration..." << endl;
        //cin.get(); // Wait for user input
        for(int fangle = 0; fangle <= 1800; fangle += 100) {
            angle = (float)(fangle / 10.0f);
            //ESP_LOGI(TAGS, "Moving to %f degrees\n", angle);
            cout << "Moving to " << angle << " degrees" << endl;
            set_servo_angle_float(angle);
            uint32_t dutylen = ledc_get_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
            ESP_LOGI(TAGS, "Duty Len: %d [ms]\n", dutylen);
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
        float fangle = angle * 10.0f;
        while(fangle >= 0) {
            angle = fangle / 10.0f;
            ESP_LOGI(TAGS, "Moving to %4.2f degrees\n", angle);
            set_servo_angle_float(angle);
            uint32_t dutylen = ledc_get_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
            ESP_LOGI(TAGS, "Duty Len: %d [ms]\n", dutylen);
            vTaskDelay(pdMS_TO_TICKS(1000));
            fangle -= 50;                           //reducing the angle by 5 degrees in each step
        }
        vTaskDelay(pdMS_TO_TICKS(3000));            //wait for 3 seconds before ending the loops
        count++;
    } while (count <  4);

    vTaskDelete(NULL); 
}

static std::string demangle(const char* name)
{
    int status = 0;
    char* result = abi::__cxa_demangle(name, NULL, NULL, &status);
    string str_result;
    if (status == 0) {
        str_result = result;
    } else {
        str_result = name;
    }
    free(result);
    return str_result;
}

void set_servo_angle_float(float angle) {
    // 1. Limit the angle (Safety-Clamp)   the testet servo has 180°
    if (angle < SERVO_MIN_DEGREE) angle = SERVO_MIN_DEGREE;
    if (angle > SERVO_MAX_DEGREE) angle = SERVO_MAX_DEGREE;

    // 2. Linear interpolation of the pulse width (float)
    float pulsewidth_us = SERVO_MIN_PULSEWIDTH_US + 
        ((SERVO_MAX_PULSEWIDTH_US - SERVO_MIN_PULSEWIDTH_US) * (angle / SERVO_MAX_DEGREE));

    // 3. Conversion to duty cycle (12-bit)
    // We add 0.5f before casting to uint32_t to ensure correct rounding
    uint32_t duty = (uint32_t)((pulsewidth_us * (float)SERVO_DUTY_RESOLUTION / SERVO_PERIOD_US) + 0.5f);
    cout << "Calculated duty for angle: " << angle << " °: " << duty << " Pulse width: " << pulsewidth_us << " us)" << endl;
    // 4. Hardware-Update
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, duty);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
}