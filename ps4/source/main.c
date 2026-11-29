
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

#include <orbis/Pad.h>
#include <orbis/UserService.h>
#include <orbis/libkernel.h>

#include "plugin_common.h"
#include "menu_render.h"

#define PROFILE_PATH "/data/GoldHEN/NoahsModz_profile.dat"
#define PROFILE_TEMP_PATH "/data/GoldHEN/NoahsModz_profile.tmp"
#define PROFILE_MAGIC 0x4E4D5A31
#define PROFILE_VERSION 1

attr_public const char *g_pluginName = "Noah's Modz";
attr_public const char *g_pluginDesc = "GTA V Story Mode Only";
attr_public const char *g_pluginAuth = "Noah's Modz";
attr_public uint32_t g_pluginVersion = 0x00000100;

#define PAGE_COUNT 12
#define MAIN_OPTION_COUNT 11
#define MAX_PAGE_OPTIONS 16
#define DISPLAY_TEXT_LENGTH 64
#define ACHIEVEMENT_COUNT 8

typedef struct {
    uint32_t magic;
    uint32_t version;
    uint32_t accountXP;
    uint32_t featuresUsed;
    uint32_t menuOpens;
    uint32_t playtimeSeconds;
    uint8_t achievements[ACHIEVEMENT_COUNT];
} NoahProfile;

static volatile int g_inputRunning = 0;
static int g_padHandle = -1;
static OrbisPthread g_inputThread;
static int g_inputThreadStarted = 0;

static volatile int g_menuOpen = 0;
static int g_currentPage = 0;
static int g_selectedIndex = 0;

static NoahMenuDrawList g_menuDrawList;
static uint8_t g_toggleStates[PAGE_COUNT][MAX_PAGE_OPTIONS];

static uint32_t g_accountXP = 0;
static uint32_t g_featuresUsed = 0;
static uint32_t g_menuOpens = 0;
static uint32_t g_sessionSeconds = 0;
static uint32_t g_sessionTicks = 0;

static uint8_t g_achievementUnlocked[ACHIEVEMENT_COUNT];

static const char *g_pageNames[PAGE_COUNT] = {
    "Main Menu",
    "Player",
    "Weapons",
    "Vehicles",
    "Teleport",
    "World",
    "Time",
    "Weather",
    "Misc",
    "Settings",
    "Account",
    "Achievements"
};

static const char *g_mainOptions[MAIN_OPTION_COUNT] = {
    "Player",
    "Weapons",
    "Vehicles",
    "Teleport",
    "World",
    "Time",
    "Weather",
    "Misc",
    "Settings",
    "Account",
    "Achievements"
};

static const char *g_playerOptions[] = {
    "God Mode",
    "Never Wanted",
    "Infinite Stamina",
    "Super Jump",
    "Fast Run",
    "No Ragdoll",
    "Max Health"
};

static const char *g_weaponOptions[] = {
    "Infinite Ammo",
    "No Reload",
    "Explosive Ammo",
    "Fire Ammo",
    "Vehicle Rockets",
    "Weapon Loadout"
};

static const char *g_vehicleOptions[] = {
    "Vehicle Spawner",
    "Repair Vehicle",
    "Vehicle God Mode",
    "Speed Boost",
    "Vehicle Colours",
    "Personal Vehicle"
};

static const char *g_teleportOptions[] = {
    "Waypoint Teleport",
    "Airport",
    "Military Base",
    "Mount Chiliad",
    "City Centre",
    "Custom Coordinates"
};

static const char *g_worldOptions[] = {
    "Traffic Control",
    "Pedestrian Control",
    "Gravity",
    "World Speed",
    "Clear Area"
};

static const char *g_timeOptions[] = {
    "Morning",
    "Midday",
    "Evening",
    "Midnight",
    "Freeze Time"
};

static const char *g_weatherOptions[] = {
    "Sunny",
    "Clear",
    "Cloudy",
    "Rain",
    "Thunder",
    "Snow"
};

static const char *g_miscOptions[] = {
    "Cash Options",
    "Unlock Extras",
    "Map Options",
    "Game Options"
};

static const char *g_settingsOptions[] = {
    "Menu Position",
    "Menu Scale",
    "Sound",
    "Theme",
    "Reset Menu"
};

static const char *g_accountOptions[] = {
    "Profile Overview",
    "View XP",
    "View Level",
    "View Playtime",
    "Features Used",
    "Menu Opens",
    "Reset Local Profile"
};

static const char *g_achievementOptions[ACHIEVEMENT_COUNT] = {
    "First Launch",
    "First Menu Open",
    "Menu Regular",
    "Feature Explorer",
    "Feature Expert",
    "Level 5",
    "Level 10",
    "Ten Minutes Played"
};

static uint32_t GetAccountLevel(void)
{
    return (g_accountXP / 100) + 1;
}

static void UpdateAchievements(void)
{
    if (g_menuOpens >= 1)
        g_achievementUnlocked[1] = 1;

    if (g_menuOpens >= 10)
        g_achievementUnlocked[2] = 1;

    if (g_featuresUsed >= 10)
        g_achievementUnlocked[3] = 1;

    if (g_featuresUsed >= 50)
        g_achievementUnlocked[4] = 1;

    if (GetAccountLevel() >= 5)
        g_achievementUnlocked[5] = 1;

    if (GetAccountLevel() >= 10)
        g_achievementUnlocked[6] = 1;

    if (g_sessionSeconds >= 600)
        g_achievementUnlocked[7] = 1;
}

static void SaveLocalProfile(void)
{
    NoahProfile profile;

    memset(&profile, 0, sizeof(profile));

    profile.magic = PROFILE_MAGIC;
    profile.version = PROFILE_VERSION;
    profile.accountXP = g_accountXP;
    profile.featuresUsed = g_featuresUsed;
    profile.menuOpens = g_menuOpens;
    profile.playtimeSeconds = g_sessionSeconds;

    memcpy(
        profile.achievements,
        g_achievementUnlocked,
        sizeof(g_achievementUnlocked)
    );

    FILE *file = fopen(PROFILE_TEMP_PATH, "wb");

    if (!file) {
        final_printf("[Account] Could not open profile for saving\n");
        return;
    }

    size_t written = fwrite(&profile, sizeof(profile), 1, file);
    fclose(file);

    if (written != 1) {
        remove(PROFILE_TEMP_PATH);
        final_printf("[Account] Profile write failed\n");
        return;
    }

    if (rename(PROFILE_TEMP_PATH, PROFILE_PATH) != 0) {
        final_printf("[Account] Profile replacement failed\n");
        return;
    }

    final_printf("[Account] Profile saved\n");
}

static void LoadLocalProfile(void)
{
    NoahProfile profile;

    memset(&profile, 0, sizeof(profile));

    FILE *file = fopen(PROFILE_PATH, "rb");

    if (!file) {
        g_accountXP = 0;
        g_featuresUsed = 0;
        g_menuOpens = 0;
        g_sessionSeconds = 0;

        memset(
            g_achievementUnlocked,
            0,
            sizeof(g_achievementUnlocked)
        );

        g_achievementUnlocked[0] = 1;

        final_printf("[Account] Creating new local profile\n");
        SaveLocalProfile();
        return;
    }

    size_t readCount = fread(&profile, sizeof(profile), 1, file);
    fclose(file);

    if (readCount != 1 ||
        profile.magic != PROFILE_MAGIC ||
        profile.version != PROFILE_VERSION) {

        final_printf("[Account] Invalid profile detected\n");

        g_accountXP = 0;
        g_featuresUsed = 0;
        g_menuOpens = 0;
        g_sessionSeconds = 0;

        memset(
            g_achievementUnlocked,
            0,
            sizeof(g_achievementUnlocked)
        );

        g_achievementUnlocked[0] = 1;

        SaveLocalProfile();
        return;
    }

    g_accountXP = profile.accountXP;
    g_featuresUsed = profile.featuresUsed;
    g_menuOpens = profile.menuOpens;
    g_sessionSeconds = profile.playtimeSeconds;

    memcpy(
        g_achievementUnlocked,
        profile.achievements,
        sizeof(g_achievementUnlocked)
    );

    UpdateAchievements();

    final_printf("[Account] Profile loaded successfully\n");
    final_printf("[Account] Level: %u\n", GetAccountLevel());
    final_printf("[Account] XP: %u\n", g_accountXP);
}

static void AwardXP(uint32_t amount)
{
    g_accountXP += amount;
    SaveLocalProfile();
}

static void RegisterFeatureUse(void)
{
    g_featuresUsed++;
    AwardXP(5);
    UpdateAchievements();
    SaveLocalProfile();
}

static void PrintAccountOverview(void)
{
    final_printf("\n[Noah's Modz] LOCAL ACCOUNT PROFILE\n");
    final_printf("[Account] Level: %u\n", GetAccountLevel());
    final_printf("[Account] XP: %u\n", g_accountXP);
    final_printf("[Account] XP to next level: %u\n",
        100 - (g_accountXP % 100));
    final_printf("[Account] Features used: %u\n", g_featuresUsed);
    final_printf("[Account] Menu opens: %u\n", g_menuOpens);
    final_printf("[Account] Total playtime: %u minutes, %u seconds\n",
        g_sessionSeconds / 60,
        g_sessionSeconds % 60);
}

static void PrintAchievementStatus(int index)
{
    if (index < 0 || index >= ACHIEVEMENT_COUNT)
        return;

    final_printf(
        "[Noah's Modz] Achievement: %s [%s]\n",
        g_achievementOptions[index],
        g_achievementUnlocked[index] ? "UNLOCKED" : "LOCKED"
    );
}

static void ResetLocalProfile(void)
{
    g_accountXP = 0;
    g_featuresUsed = 0;
    g_menuOpens = 0;
    g_sessionSeconds = 0;
    g_sessionTicks = 0;

    memset(
        g_achievementUnlocked,
        0,
        sizeof(g_achievementUnlocked)
    );

    g_achievementUnlocked[0] = 1;

    UpdateAchievements();
    SaveLocalProfile();

    final_printf("[Noah's Modz] Local profile reset\n");
}

static const char **GetCurrentOptions(int *count)
{
    switch (g_currentPage) {
        case 0:
            *count = MAIN_OPTION_COUNT;
            return g_mainOptions;

        case 1:
            *count = sizeof(g_playerOptions) / sizeof(g_playerOptions[0]);
            return g_playerOptions;

        case 2:
            *count = sizeof(g_weaponOptions) / sizeof(g_weaponOptions[0]);
            return g_weaponOptions;

        case 3:
            *count = sizeof(g_vehicleOptions) / sizeof(g_vehicleOptions[0]);
            return g_vehicleOptions;

        case 4:
            *count = sizeof(g_teleportOptions) / sizeof(g_teleportOptions[0]);
            return g_teleportOptions;

        case 5:
            *count = sizeof(g_worldOptions) / sizeof(g_worldOptions[0]);
            return g_worldOptions;

        case 6:
            *count = sizeof(g_timeOptions) / sizeof(g_timeOptions[0]);
            return g_timeOptions;

        case 7:
            *count = sizeof(g_weatherOptions) / sizeof(g_weatherOptions[0]);
            return g_weatherOptions;

        case 8:
            *count = sizeof(g_miscOptions) / sizeof(g_miscOptions[0]);
            return g_miscOptions;

        case 9:
            *count = sizeof(g_settingsOptions) / sizeof(g_settingsOptions[0]);
            return g_settingsOptions;

        case 10:
            *count = sizeof(g_accountOptions) / sizeof(g_accountOptions[0]);
            return g_accountOptions;

        case 11:
            *count = ACHIEVEMENT_COUNT;
            return g_achievementOptions;

        default:
            *count = 0;
            return NULL;
    }
}

static int IsToggleOption(int page, int index)
{
    switch (page) {
        case 1:
            return index >= 0 && index <= 5;

        case 2:
            return index >= 0 && index <= 4;

        case 3:
            return index == 2 || index == 3;

        case 5:
            return index >= 0 && index <= 3;

        case 6:
            return index == 4;

        case 9:
            return index == 2;

        default:
            return 0;
    }
}

static void BuildDisplayOptions(
    const char **options,
    int optionCount,
    char displayOptions[MAX_PAGE_OPTIONS][DISPLAY_TEXT_LENGTH]
)
{
    for (int i = 0; i < optionCount && i < MAX_PAGE_OPTIONS; i++) {
        if (g_currentPage == 11) {
            snprintf(
                displayOptions[i],
                DISPLAY_TEXT_LENGTH,
                "%s [%s]",
                options[i],
                g_achievementUnlocked[i] ? "UNLOCKED" : "LOCKED"
            );
        } else if (IsToggleOption(g_currentPage, i)) {
            snprintf(
                displayOptions[i],
                DISPLAY_TEXT_LENGTH,
                "%s [%s]",
                options[i],
                g_toggleStates[g_currentPage][i] ? "ON" : "OFF"
            );
        } else {
            snprintf(
                displayOptions[i],
                DISPLAY_TEXT_LENGTH,
                "%s",
                options[i]
            );
        }
    }
}

static void RefreshMenu(void)
{
    int optionCount = 0;
    const char **options = GetCurrentOptions(&optionCount);

    char displayOptions[MAX_PAGE_OPTIONS][DISPLAY_TEXT_LENGTH];
    const char *displayPointers[MAX_PAGE_OPTIONS];

    if (optionCount > MAX_PAGE_OPTIONS)
        optionCount = MAX_PAGE_OPTIONS;

    BuildDisplayOptions(options, optionCount, displayOptions);

    for (int i = 0; i < optionCount; i++)
        displayPointers[i] = displayOptions[i];

    NoahMenuRender_Build(
        &g_menuDrawList,
        g_pageNames[g_currentPage],
        displayPointers,
        optionCount,
        g_selectedIndex
    );
}

static void PrintMenuState(void)
{
    int optionCount = 0;
    const char **options = GetCurrentOptions(&optionCount);

    RefreshMenu();

    final_printf(
        "[Noah's Modz] Page: %s\n",
        g_pageNames[g_currentPage]
    );

    for (int i = 0; i < optionCount; i++) {
        if (g_currentPage == 11) {
            final_printf(
                "[Noah's Modz] %s %s [%s]\n",
                i == g_selectedIndex ? ">" : " ",
                options[i],
                g_achievementUnlocked[i] ? "UNLOCKED" : "LOCKED"
            );
        } else if (IsToggleOption(g_currentPage, i)) {
            final_printf(
                "[Noah's Modz] %s %s [%s]\n",
                i == g_selectedIndex ? ">" : " ",
                options[i],
                g_toggleStates[g_currentPage][i] ? "ON" : "OFF"
            );
        } else {
            final_printf(
                "[Noah's Modz] %s %s\n",
                i == g_selectedIndex ? ">" : " ",
                options[i]
            );
        }
    }
}

static void NavigateUp(void)
{
    int optionCount = 0;
    GetCurrentOptions(&optionCount);

    if (optionCount <= 0)
        return;

    if (g_selectedIndex == 0)
        g_selectedIndex = optionCount - 1;
    else
        g_selectedIndex--;

    PrintMenuState();
}

static void NavigateDown(void)
{
    int optionCount = 0;
    GetCurrentOptions(&optionCount);

    if (optionCount <= 0)
        return;

    g_selectedIndex++;

    if (g_selectedIndex >= optionCount)
        g_selectedIndex = 0;

    PrintMenuState();
}

static void SelectAccountOption(int index)
{
    switch (index) {
        case 0:
            PrintAccountOverview();
            break;

        case 1:
            final_printf("[Account] XP: %u\n", g_accountXP);
            break;

        case 2:
            final_printf("[Account] Level: %u\n", GetAccountLevel());
            break;

        case 3:
            final_printf(
                "[Account] Playtime: %u minutes, %u seconds\n",
                g_sessionSeconds / 60,
                g_sessionSeconds % 60
            );
            break;

        case 4:
            final_printf("[Account] Features used: %u\n", g_featuresUsed);
            break;

        case 5:
            final_printf("[Account] Menu opens: %u\n", g_menuOpens);
            break;

        case 6:
            ResetLocalProfile();
            break;

        default:
            break;
    }
}

static void SelectOption(void)
{
    if (g_currentPage == 0) {
        g_currentPage = g_selectedIndex + 1;
        g_selectedIndex = 0;

        if (g_currentPage == 11) {
            g_achievementUnlocked[0] = 1;
            UpdateAchievements();
            SaveLocalProfile();
        }

        PrintMenuState();
        return;
    }

    int optionCount = 0;
    const char **options = GetCurrentOptions(&optionCount);

    if (g_selectedIndex < 0 || g_selectedIndex >= optionCount)
        return;

    if (g_currentPage == 10) {
        SelectAccountOption(g_selectedIndex);
        PrintMenuState();
        return;
    }

    if (g_currentPage == 11) {
        PrintAchievementStatus(g_selectedIndex);
        PrintMenuState();
        return;
    }

    if (IsToggleOption(g_currentPage, g_selectedIndex)) {
        g_toggleStates[g_currentPage][g_selectedIndex] =
            !g_toggleStates[g_currentPage][g_selectedIndex];

        RegisterFeatureUse();

        final_printf(
            "[Noah's Modz] %s: %s\n",
            options[g_selectedIndex],
            g_toggleStates[g_currentPage][g_selectedIndex] ? "ON" : "OFF"
        );

        PrintMenuState();
        return;
    }

    RegisterFeatureUse();

    final_printf(
        "[Noah's Modz] Selected: %s\n",
        options[g_selectedIndex]
    );

    PrintMenuState();
}

static void GoBack(void)
{
    if (g_currentPage != 0) {
        g_currentPage = 0;
        g_selectedIndex = 0;

        PrintMenuState();
        return;
    }

    g_menuOpen = 0;
    final_printf("[Noah's Modz] Menu closed\n");
}

static void HandleButtonPress(uint32_t button)
{
    if (button == ORBIS_PAD_BUTTON_R1) {
        g_menuOpen = !g_menuOpen;

        if (g_menuOpen) {
            g_currentPage = 0;
            g_selectedIndex = 0;

            g_menuOpens++;
            AwardXP(10);
            UpdateAchievements();
            SaveLocalProfile();

            PrintMenuState();

            final_printf("[Noah's Modz] Menu opened\n");
        } else {
            final_printf("[Noah's Modz] Menu closed\n");
        }

        return;
    }

    if (!g_menuOpen)
        return;

    if (button == ORBIS_PAD_BUTTON_UP) {
        NavigateUp();
    } else if (button == ORBIS_PAD_BUTTON_DOWN) {
        NavigateDown();
    } else if (button == ORBIS_PAD_BUTTON_CROSS) {
        SelectOption();
    } else if (button == ORBIS_PAD_BUTTON_CIRCLE) {
        GoBack();
    }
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
            uint32_t pressedButtons = currentButtons & ~previousButtons;

            uint32_t openCombo =
                ORBIS_PAD_BUTTON_R1 | ORBIS_PAD_BUTTON_DOWN;

            int comboPressed =
                (currentButtons & openCombo) == openCombo &&
                (previousButtons & openCombo) != openCombo;

            if (comboPressed)
                HandleButtonPress(ORBIS_PAD_BUTTON_R1);

            if (pressedButtons & ORBIS_PAD_BUTTON_UP)
                HandleButtonPress(ORBIS_PAD_BUTTON_UP);

            if ((pressedButtons & ORBIS_PAD_BUTTON_DOWN) && !comboPressed)
                HandleButtonPress(ORBIS_PAD_BUTTON_DOWN);

            if (pressedButtons & ORBIS_PAD_BUTTON_CROSS)
                HandleButtonPress(ORBIS_PAD_BUTTON_CROSS);

            if (pressedButtons & ORBIS_PAD_BUTTON_CIRCLE)
                HandleButtonPress(ORBIS_PAD_BUTTON_CIRCLE);

            previousButtons = currentButtons;
        }

        g_sessionTicks++;

        if (g_sessionTicks >= 100) {
            g_sessionTicks = 0;
            g_sessionSeconds++;

            UpdateAchievements();

            if ((g_sessionSeconds % 30) == 0)
                SaveLocalProfile();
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

static void *StartupNotificationThread(void *argument)
{
    (void)argument;

    NotifyStatic(TEX_ICON_SYSTEM, "Noah Modz Loaded");
    sceKernelUsleep(7000000);

    NotifyStatic(TEX_ICON_SYSTEM, "Thank you for using Noah Modz");
    sceKernelUsleep(7000000);

    NotifyStatic(
        TEX_ICON_SYSTEM,
        "Don't forget to join our discord: https://discord.gg/kzmRBmZuGy"
    );
    sceKernelUsleep(7000000);

    NotifyStatic(TEX_ICON_SYSTEM, "R1 + Down D-pad to open");

    return NULL;
}

int32_t attr_public plugin_load(
    int32_t argc,
    const char *argv[]
)
{
    (void)argc;
    (void)argv;

    memset(g_toggleStates, 0, sizeof(g_toggleStates));

    g_accountXP = 0;
    g_featuresUsed = 0;
    g_menuOpens = 0;
    g_sessionSeconds = 0;
    g_sessionTicks = 0;

    memset(
        g_achievementUnlocked,
        0,
        sizeof(g_achievementUnlocked)
    );

    NoahMenuDrawList_Reset(&g_menuDrawList);

    LoadLocalProfile();

    g_achievementUnlocked[0] = 1;
    SaveLocalProfile();

    final_printf("[Noah's Modz] Plugin Started\n");
    final_printf("[Noah's Modz] Version: 1.0.0\n");
    final_printf("[Noah's Modz] GTA V Story Mode Only\n");
    final_printf("[Noah's Modz] Persistent account system initialised\n");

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

    OrbisPthread notificationThread;

    int32_t notificationResult = scePthreadCreate(
        &notificationThread,
        NULL,
        StartupNotificationThread,
        NULL,
        "NoahsModzNotify"
    );

    if (notificationResult == 0) {
        scePthreadDetach(notificationThread);
        final_printf("[Noah's Modz] Startup notification thread created\n");
    } else {
        final_printf(
            "[Noah's Modz] Notification thread creation failed: 0x%08X\n",
            (unsigned int)notificationResult
        );
    }

    return 0;
}

int32_t attr_public plugin_unload(
    int32_t argc,
    const char *argv[]
)
{
    (void)argc;
    (void)argv;

    g_inputRunning = 0;

    if (g_inputThreadStarted) {
        scePthreadJoin(g_inputThread, NULL);
        g_inputThreadStarted = 0;
    }

    SaveLocalProfile();

    final_printf("[Noah's Modz] Plugin Unloaded\n");

    return 0;
}

s32 attr_module_hidden module_start(
    s64 argc,
    const void *args
)
{
    (void)argc;
    (void)args;

    return 0;
}

s32 attr_module_hidden module_stop(
    s64 argc,
    const void *args
)
{
    (void)argc;
    (void)args;

    return 0;
}
