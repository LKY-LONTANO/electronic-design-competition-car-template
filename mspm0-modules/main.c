/*
 * Copyright (c) 2021, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "ti_msp_dl_config.h"
#include "main.h"

/* ============================================================
 * Menu action handler examples — replace with real logic
 * ============================================================ */

static void actionDemo(const char *name)
{
    OLED_Clear();
    OLED_Display_string_5x7(0, 0, name);
    OLED_Display_string_5x7(0, 2, "Running...");
    Menu_ExitToBrowse();
}

static void actionSensorTest(void)   { actionDemo("Sensor Test"); }
static void actionPidConfig(void)    { actionDemo("PID Config"); }
static void actionOledConfig(void)   { actionDemo("OLED Config"); }
static void actionSystemInfo(void)   { actionDemo("System Info"); }

static const MenuItem_t g_menuItems[] = {
    {"Sensor Test",   actionSensorTest},
    {"PID Config",    actionPidConfig},
    {"OLED Config",   actionOledConfig},
    {"System Info",   actionSystemInfo},
};

int main(void)
{
    SYSCFG_DL_init();
    SysTick_Init();

    OLED_Init();
    OLED_ColorTurn(0);
    OLED_DisplayTurn(0);
    OLED_Clear();

    /* Don't remove this! */
    Interrupt_Init();

    /* Menu system */
    Menu_SetItems(g_menuItems, sizeof(g_menuItems) / sizeof(g_menuItems[0]));
    Menu_Init();

    while (1)
    {
        Menu_Tick();
    }
}
