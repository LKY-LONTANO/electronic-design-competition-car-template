#include "system_info.h"
#include "oled.h"

void SystemInfo_Init(void)
{
    OLED_Clear();
    /* TODO: gather system info (clock, version, etc.) */
}

void SystemInfo_Tick(void)
{
    /* TODO: display system information */
    OLED_Display_string_5x7(0, 0, "System Info");
    OLED_Display_string_5x7(0, 2, "No info available");
}

void SystemInfo_Exit(void)
{
    OLED_Clear();
}
