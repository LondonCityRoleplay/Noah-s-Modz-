#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

#include "plugin_common.h"

attr_public const char *g_pluginName = "Noah's Modz";

attr_public const char *g_pluginDesc =
    "GTA V Story Mode Only";

attr_public const char *g_pluginAuth = "Noah's Modz";

attr_public uint32_t g_pluginVersion = 0x00000100;

int32_t attr_public plugin_load(
    int32_t argc,
    const char* argv[]
) {
    (void)argc;
    (void)argv;

    final_printf("[Noah's Modz] Plugin Started\n");

    final_printf(
        "[Noah's Modz] Version: 1.0.0\n"
    );

    final_printf(
        "[Noah's Modz] GTA V Story Mode Only\n"
    );

    NotifyStatic(
        TEX_ICON_SYSTEM,
        "Noah's Modz loaded"
    );

    return 0;
}

int32_t attr_public plugin_unload(
    int32_t argc,
    const char* argv[]
) {
    (void)argc;
    (void)argv;

    final_printf(
        "[Noah's Modz] Plugin Unloaded\n"
    );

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
