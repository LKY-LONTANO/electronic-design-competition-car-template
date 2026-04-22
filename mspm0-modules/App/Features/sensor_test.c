#include "sensor_test.h"
#include "oled.h"

void SensorTest_Init(void)
{
    OLED_Clear();
    /* TODO: init sensor hardware, read initial values */
}

void SensorTest_Tick(void)
{
    /* TODO: read sensor data, update display */
    OLED_Display_string_5x7(0, 0, "Sensor Test");
    OLED_Display_string_5x7(0, 2, "No sensor data");
}

void SensorTest_Exit(void)
{
    OLED_Clear();
}
