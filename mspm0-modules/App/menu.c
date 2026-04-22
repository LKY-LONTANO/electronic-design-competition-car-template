#include "menu.h"
#include "key.h"
#include "oled.h"
#include "clock.h"

/* ============================================================
   Internal constants

   SH1106 128x64 OLED, 5x7 font:
     - ~21 chars per row (6px each including spacing)
     - 8 rows (pages 0-7)
   ============================================================ */

#define MENU_MAX_ITEMS      8
#define MENU_VISIBLE_ITEMS  6       /* max items visible at once */
#define MENU_ROW_STEP       1       /* 1 page per row for 5x7 font */
#define MENU_TITLE_Y        0       /* row 0 */
#define MENU_FIRST_ITEM_Y   1       /* first item starts at page 1 */

/* ============================================================
   Internal state
   ============================================================ */

static MenuItem_t   s_items[MENU_MAX_ITEMS];
static uint8_t      s_itemCount   = 0;
static uint8_t      s_cursorIdx   = 0;
static MenuState_t  s_state       = MENU_STATE_IDLE;
static uint32_t     s_idleStartMs = 0;
static uint8_t      s_splashShown = 0;

/* ============================================================
   Internal helpers
   ============================================================ */

static void renderBrowse(void)
{
    uint8_t i;
    uint8_t scroll = 0;

    OLED_Clear();

    /* Title at row 0 */
    OLED_Display_string_5x7(0, MENU_TITLE_Y, "== Menu ==");

    /* Determine scroll offset if items exceed visible area */
    if (s_itemCount > MENU_VISIBLE_ITEMS &&
        s_cursorIdx >= MENU_VISIBLE_ITEMS) {
        scroll = s_cursorIdx - MENU_VISIBLE_ITEMS + 1;
    }

    /* Visible items starting at row 1 */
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

static void renderSplash(void)
{
    OLED_Clear();
    OLED_Display_string_5x7(16, 1, "MSPM0G3507");
    OLED_Display_string_5x7(12, 3, "OLED Menu Demo");
    OLED_Display_string_5x7(4,  6, "Press KEY to start");
}

/*
 * Show a confirmation screen after selecting a menu item.
 * Displays the function name and waits for a key press.
 */
static void renderAction(void)
{
    const char *name = s_items[s_cursorIdx].label;
    uint8_t nameLen = 0;
    const char *p = name;
    while (*p++) nameLen++;

    /* Center the name horizontally: (128 - nameLen*6) / 2 */
    uint8_t x = (128 - nameLen * 6) / 2;

    OLED_Clear();
    OLED_Display_string_5x7(0, 1, "[");
    OLED_Display_string_5x7(6, 1, name);
    OLED_Display_string_5x7(6 + nameLen * 6, 1, "]");
    OLED_Display_string_5x7(8, 3, "Press KEY_BACK");
    OLED_Display_string_5x7(12, 4, "to exit");

    /* Execute the action after showing the screen */
    if (s_items[s_cursorIdx].action != NULL) {
        s_items[s_cursorIdx].action();
    }
}

static void enterAction(void)
{
    if (s_cursorIdx < s_itemCount && s_items[s_cursorIdx].action != NULL) {
        s_state = MENU_STATE_RUNNING;
        renderAction();
    }
}

/* ============================================================
   Public API
   ============================================================ */

void Menu_Init(void)
{
    renderSplash();
    s_idleStartMs = tick_ms;
    s_state = MENU_STATE_IDLE;
}

void Menu_Tick(void)
{
    KeyId_t key = Key_Scan();

    switch (s_state) {
        case MENU_STATE_IDLE:
            /* Auto-transition to BROWSE after any key or timeout */
            if (key != KEY_NONE || (tick_ms - s_idleStartMs) > 3000) {
                if (!s_splashShown) {
                    renderSplash();
                    s_splashShown = 1;
                }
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
            } else if (key == KEY_OK) {
                enterAction();
            }
            break;

        case MENU_STATE_RUNNING:
            /* Action screen shown, wait for KEY_BACK to return */
            if (key == KEY_BACK || key == KEY_OK) {
                Menu_ExitToBrowse();
            }
            break;

        default:
            s_state = MENU_STATE_IDLE;
            break;
    }
}

MenuState_t Menu_GetState(void)
{
    return s_state;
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

void Menu_ExitToBrowse(void)
{
    s_state = MENU_STATE_BROWSE;
    renderBrowse();
}
