#ifndef _MENU_H_
#define _MENU_H_

#include <stdint.h>

/* OLED menu for MSPM0G3507.
 *
 * Usage: each menu item provides a single run() function.
 * When selected, the menu calls run() which blocks until
 * the user presses KEY_BACK inside it, then returns to menu.
 */

typedef enum {
    MENU_STATE_IDLE = 0,
    MENU_STATE_BROWSE
} MenuState_t;

typedef void (*MenuRunFunc_t)(void);

typedef struct {
    const char *label;
    MenuRunFunc_t run;
} MenuItem_t;

void Menu_Init(void);
void Menu_Tick(void);
void Menu_SetItems(const MenuItem_t *items, uint8_t count);

#endif /* _MENU_H_ */
