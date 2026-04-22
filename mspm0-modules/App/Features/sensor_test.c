#include "sensor_test.h"
#include "key.h"
#include "oled.h"

void SensorTest_Run(void)
{
    OLED_Clear();
    /* TODO: init sensor hardware */

    while (Key_Scan() != KEY_BACK) {
        /* TODO: read sensor data, update display */
        OLED_Display_string_5x7(0, 0, "Sensor Test");
        OLED_Display_string_5x7(0, 2, "No sensor data");
    }

    OLED_Clear();
}
