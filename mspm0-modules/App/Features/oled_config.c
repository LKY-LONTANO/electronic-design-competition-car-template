#include "oled_config.h"
#include "key.h"
#include "oled.h"

void OledConfig_Run(void)
{
    OLED_Clear();

    while (Key_Scan() != KEY_BACK) {
        /* TODO: display OLED settings, allow KEY_NEXT/KEY_OK to adjust */
        OLED_Display_string_5x7(0, 0, "OLED Config");
        OLED_Display_string_5x7(0, 2, "No config data");
    }

    OLED_Clear();
}
