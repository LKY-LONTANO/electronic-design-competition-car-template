#include "system_info.h"
#include "key.h"
#include "oled.h"

void SystemInfo_Run(void)
{
    OLED_Clear();

    while (Key_Scan() != KEY_BACK) {
        OLED_Display_string_5x7(0, 0, "System Info");
        OLED_Display_string_5x7(0, 2, "No info available");
    }

    OLED_Clear();
}
