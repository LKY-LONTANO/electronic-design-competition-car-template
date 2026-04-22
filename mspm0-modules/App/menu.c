#include "menu.h"
#include "key.h"
#include "oled.h"
#include "clock.h"

/* ============================================================
   SH1106 128x64 OLED, 5x7 font:
     - ~21 chars per row (6px each including spacing)
     - 8 rows (pages 0-7)
   ============================================================ */

#define MENU_MAX_ITEMS      8
#define MENU_VISIBLE_ITEMS  6
#define MENU_ROW_STEP       1
#define MENU_TITLE_Y        0
#define MENU_FIRST_ITEM_Y   1

/* ============================================================
   Internal state
   ============================================================ */

static MenuItem_t   s_items[MENU_MAX_ITEMS];
static uint8_t      s_itemCount   = 0;
static uint8_t      s_cursorIdx   = 0;
static MenuState_t  s_state       = MENU_STATE_IDLE;
static uint32_t     s_idleStartMs = 0;

/* ============================================================
   Internal helpers
   ============================================================ */

static void renderBrowse(void)
{
    uint8_t i;
    uint8_t scroll = 0;

    OLED_Clear();
    OLED_Display_string_5x7(0, MENU_TITLE_Y, "== Menu ==");

    if (s_itemCount > MENU_VISIBLE_ITEMS && s_cursorIdx >= MENU_VISIBLE_ITEMS) {
        scroll = s_cursorIdx - MENU_VISIBLE_ITEMS + 1;
    }

    for (i = 0; i < s_itemCount; i++) {
        uint8_t visibleRow = i - scroll;
        if (visibleRow >= MENU_VISIBLE_ITEMS) {
            break;
        }
        uint8_t y = MENU_FIRST_ITEM_Y + (visibleRow * MENU_ROW_STEP);
        if (i == s_cursorIdx) {
            OLED_Display_string_5x7(0, y, ">");
            OLED_Display_string_5x7(8, y, s_items[i].label);
        } else {
            OLED_Display_string_5x7(0, y, "  ");
            OLED_Display_string_5x7(8, y, s_items[i].label);
        }
    }
}

/* ============================================================
   Public API
   ============================================================ */

void Menu_Init(void)
{
    OLED_Clear();
    OLED_Display_string_5x7(16, 1, "MSPM0G3507");
    OLED_Display_string_5x7(12, 3, "OLED Menu Demo");
    OLED_Display_string_5x7(4,  6, "Press KEY to start");
    s_idleStartMs = tick_ms;
    s_state = MENU_STATE_IDLE;
}

void Menu_Tick(void)
{
    KeyId_t key = Key_Scan();

    switch (s_state) {
        case MENU_STATE_IDLE:
            if (key != KEY_NONE || (tick_ms - s_idleStartMs) > 3000) {
                s_state = MENU_STATE_BROWSE;
                s_cursorIdx = 0;
                renderBrowse();
            }
            break;

        case MENU_STATE_BROWSE:
            if (key == KEY_NEXT) {
                s_cursorIdx++;
                if (s_cursorIdx >= s_itemCount) {
                    s_cursorIdx = 0;
                }
                renderBrowse();
            } else if (key == KEY_OK && s_cursorIdx < s_itemCount && s_items[s_cursorIdx].run) {
                s_items[s_cursorIdx].run();
                s_state = MENU_STATE_BROWSE;
                renderBrowse();
            }
            break;
    }
}

void Menu_SetItems(const MenuItem_t *items, uint8_t count)
{
    if (count > MENU_MAX_ITEMS) {
        count = MENU_MAX_ITEMS;
    }
    for (uint8_t i = 0; i < count; i++) {
        s_items[i] = items[i];
    }
    s_itemCount = count;
}
