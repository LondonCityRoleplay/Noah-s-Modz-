
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

#include <orbis/Pad.h>
#include <orbis/UserService.h>
#include <orbis/libkernel.h>

#include "plugin_common.h"

attr_public const char *g_pluginName = "Noah's Modz";
attr_public const char *g_pluginDesc = "GTA V Story Mode Only";
attr_public const char *g_pluginAuth = "Noah's Modz";
attr_public uint32_t g_pluginVersion = 0x00000100;

static volatile int g_inputRunning = 0;
static int g_padHandle = -1;
static OrbisPthread g_inputThread;
static int g_inputThreadStarted = 0;
static volatile int g_menuOpen = 0;

static void HandleButtonPress(uint32_t button)
{
    if (button == ORBIS_PAD_BUTTON_OPTIONS) {
        g_menuOpen = !g_menuOpen;

        final_printf(
            "[Noah's Modz] Menu state: %s\n",
            g_menuOpen ? "OPEN" : "CLOSED"
        );

        return;
    }

    if (!g_menuOpen)
        return;

    if (button == ORBIS_PAD_BUTTON_UP)
        final_printf("[Noah's Modz] UP\n");
    else if (button == ORBIS_PAD_BUTTON_DOWN)
        final_printf("[Noah's Modz] DOWN\n");
    else if (button == ORBIS_PAD_BUTTON_LEFT)
        final_printf("[Noah's Modz] LEFT\n");
    else if (button == ORBIS_PAD_BUTTON_RIGHT)
        final_printf("[Noah's Modz] RIGHT\n");
    else if (button == ORBIS_PAD_BUTTON_CROSS)
        final_printf("[Noah's Modz] CROSS / SELECT\n");
    else if (button == ORBIS_PAD_BUTTON_CIRCLE)
        final_printf("[Noah's Modz] CIRCLE / BACK\n");
}

static void *InputThread(void *argument)
{
    (void)argument;

    int32_t userId = ORBIS_USER_SERVICE_USER_ID_INVALID;
    uint32_t previousButtons = 0;

    OrbisPadData padData = {0};
    OrbisUserServiceInitializeParams userParams = {0};

    final_printf("[Noah's Modz] Controller thread started\n");

    int32_t padInitResult = scePadInit();

    if (padInitResult != 0) {
        final_printf(
            "[Noah's Modz] Pad initialisation failed: 0x%08X\n",
            (unsigned int)padInitResult
        );

        g_inputRunning = 0;
        return NULL;
    }

    userParams.priority = ORBIS_KERNEL_PRIO_FIFO_LOWEST;

    int32_t serviceResult = sceUserServiceInitialize(&userParams);

    if (serviceResult != 0) {
        final_printf(
            "[Noah's Modz] User service returned: 0x%08X\n",
            (unsigned int)serviceResult
        );
    }

    int32_t userResult = sceUserServiceGetInitialUser(&userId);

    if (userResult != 0) {
        final_printf(
            "[Noah's Modz] Active user lookup failed: 0x%08X\n",
            (unsigned int)userResult
        );

        g_inputRunning = 0;
        return NULL;
    }

    g_padHandle = scePadOpen(
        userId,
        ORBIS_PAD_PORT_TYPE_STANDARD,
        0,
        NULL
    );

    if (g_padHandle < 0) {
        final_printf(
            "[Noah's Modz] Controller open failed: 0x%08X\n",
            (unsigned int)g_padHandle
        );

        g_inputRunning = 0;
        return NULL;
    }

    final_printf("[Noah's Modz] Controller connected\n");

    while (g_inputRunning) {
        int32_t result = scePadReadState(g_padHandle, &padData);

        if (result == 0 && padData.connected) {
            uint32_t currentButtons = padData.buttons;
            uint32_t pressedButtons =
                currentButtons & ~previousButtons;

            if (pressedButtons & ORBIS_PAD_BUTTON_OPTIONS)
                HandleButtonPress(ORBIS_PAD_BUTTON_OPTIONS);

            if (pressedButtons & ORBIS_PAD_BUTTON_UP)
                HandleButtonPress(ORBIS_PAD_BUTTON_UP);

            if (pressedButtons & ORBIS_PAD_BUTTON_DOWN)
                HandleButtonPress(ORBIS_PAD_BUTTON_DOWN);

            if (pressedButtons & ORBIS_PAD_BUTTON_LEFT)
                HandleButtonPress(ORBIS_PAD_BUTTON_LEFT);

            if (pressedButtons & ORBIS_PAD_BUTTON_RIGHT)
                HandleButtonPress(ORBIS_PAD_BUTTON_RIGHT);

            if (pressedButtons & ORBIS_PAD_BUTTON_CROSS)
                HandleButtonPress(ORBIS_PAD_BUTTON_CROSS);

            if (pressedButtons & ORBIS_PAD_BUTTON_CIRCLE)
                HandleButtonPress(ORBIS_PAD_BUTTON_CIRCLE);

            previousButtons = currentButtons;
        }

        sceKernelUsleep(10000);
    }

    if (g_padHandle >= 0) {
        scePadClose(g_padHandle);
        g_padHandle = -1;
    }

    final_printf("[Noah's Modz] Controller thread stopped\n");

    return NULL;
}

int32_t attr_public plugin_load(
    int32_t argc,
    const char *argv[]
) {
    (void)argc;
    (void)argv;

    final_printf("[Noah's Modz] Plugin Started\n");
    final_printf("[Noah's Modz] Version: 1.0.0\n");
    final_printf("[Noah's Modz] GTA V Story Mode Only\n");

    g_inputRunning = 1;

    int32_t result = scePthreadCreate(
        &g_inputThread,
        NULL,
        InputThread,
        NULL,
        "NoahsModzInput"
    );

    if (result == 0) {
        g_inputThreadStarted = 1;
        final_printf("[Noah's Modz] Controller thread created\n");
    } else {
        g_inputRunning = 0;

        final_printf(
            "[Noah's Modz] Thread creation failed: 0x%08X\n",
            (unsigned int)result
        );
    }

    NotifyStatic(TEX_ICON_SYSTEM, "Noah's Modz loaded");

    return 0;
}

int32_t attr_public plugin_unload(
    int32_t argc,
    const char *argv[]
) {
    (void)argc;
    (void)argv;

    g_inputRunning = 0;

    if (g_inputThreadStarted) {
        scePthreadJoin(g_inputThread, NULL);
        g_inputThreadStarted = 0;
    }

    final_printf("[Noah's Modz] Plugin Unloaded\n");

    return 0;
}

s32 attr_module_hidden module_start(
    s64 argc,
    const void *args
) {
    (void)argc;
    (void)args;

    return 0;
}

s32 attr_module_hidden module_stop(
    s64 argc,
    const void *args
) {
    (void)argc;
    (void)args;

    return 0;
}
