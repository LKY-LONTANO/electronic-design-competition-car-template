#include "pid_config.h"
#include "key.h"
#include "oled.h"

void PidConfig_Run(void)
{
    OLED_Clear();
    /* TODO: load current PID parameters */

    while (Key_Scan() != KEY_BACK) {
        /* TODO: display PID params, allow KEY_NEXT/KEY_OK to adjust */
        OLED_Display_string_5x7(0, 0, "PID Config");
        OLED_Display_string_5x7(0, 2, "No PID data");
    }

    OLED_Clear();
}
