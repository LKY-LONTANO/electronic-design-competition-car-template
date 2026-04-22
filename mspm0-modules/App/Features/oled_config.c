#include "oled_config.h"
#include "oled.h"

void OledConfig_Init(void)
{
    OLED_Clear();
    /* TODO: init OLED config UI */
}

void OledConfig_Tick(void)
{
    /* TODO: display OLED settings, allow KEY_NEXT/KEY_OK to adjust */
    OLED_Display_string_5x7(0, 0, "OLED Config");
    OLED_Display_string_5x7(0, 2, "No config data");
}

void OledConfig_Exit(void)
{
    OLED_Clear();
}
