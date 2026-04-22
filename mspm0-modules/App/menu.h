#ifndef _MENU_H_
#define _MENU_H_

#include <stdint.h>

/* ============================================================
   OLED menu finite state machine for MSPM0G3507.

   States:
     MENU_STATE_IDLE     - Splash screen, transitions to BROWSE
     MENU_STATE_BROWSE   - Scroll through items with ">" cursor
     MENU_STATE_RUNNING  - Executing a selected function
   ============================================================ */

typedef enum {
    MENU_STATE_IDLE = 0,
    MENU_STATE_BROWSE,
    MENU_STATE_RUNNING
} MenuState_t;

/* Feature lifecycle callbacks */
typedef struct {
    const char *label;  /* Display text for the menu item */
    void (*init)(void); /* Called once when the item is selected */
    void (*tick)(void); /* Called each frame while the item is active */
    void (*exit)(void); /* Called when returning to menu */
} MenuItem_t;

/* Initialize the menu subsystem (clear screen, show splash) */
void Menu_Init(void);

/* Call this periodically from main loop — handles state machine */
void Menu_Tick(void);

/* Get current menu state */
MenuState_t Menu_GetState(void);

/* Register menu items. Call once before Menu_Tick. */
void Menu_SetItems(const MenuItem_t *items, uint8_t count);

/* Exit from running state back to menu. */
void Menu_ExitToBrowse(void);

#endif /* _MENU_H_ */
