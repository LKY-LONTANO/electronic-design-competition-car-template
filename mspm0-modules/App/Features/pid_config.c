#include "pid_config.h"
#include "oled.h"

void PidConfig_Init(void)
{
    OLED_Clear();
    /* TODO: load current PID parameters */
}

void PidConfig_Tick(void)
{
    /* TODO: display PID params, allow KEY_NEXT/KEY_OK to adjust */
    OLED_Display_string_5x7(0, 0, "PID Config");
    OLED_Display_string_5x7(0, 2, "No PID data");
}

void PidConfig_Exit(void)
{
    OLED_Clear();
}
