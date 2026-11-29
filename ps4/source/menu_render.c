#include "menu_render.h"
#include <stdio.h>

#define MENU_X          70.0f
#define MENU_Y          90.0f
#define MENU_WIDTH      460.0f
#define MENU_HEIGHT     540.0f

#define MENU_HEADER_H   76.0f
#define MENU_ROW_H      38.0f
#define MENU_TEXT_X     94.0f

#define MENU_LIST_Y     280.0f
#define MENU_VISIBLE    7

#define COLOUR_PANEL       0xE6101724
#define COLOUR_HEADER      0xF01B293A
#define COLOUR_CYAN        0xFF00C8FF
#define COLOUR_WHITE       0xFFFFFFFF
#define COLOUR_MUTED       0xFF9AAABD
#define COLOUR_SELECTED    0xD0209BCB
#define COLOUR_DIVIDER     0x665B7188

void NoahMenuRender_Build(
    NoahMenuDrawList *list,
    const char *pageName,
    const char **options,
    int optionCount,
    int selectedIndex
)
{
    int i;
    int startIndex;
    int endIndex;
    int visibleCount;
    char pageCounter[32];
    float rowY;

    if (list == 0) {
        return;
    }

    NoahMenuDrawList_Reset(list);

    if (optionCount < 0) {
        optionCount = 0;
    }

    if (selectedIndex < 0) {
        selectedIndex = 0;
    }

    if (optionCount > 0 && selectedIndex >= optionCount) {
        selectedIndex = optionCount - 1;
    }

    startIndex = 0;

    if (optionCount > MENU_VISIBLE) {
        startIndex = selectedIndex - (MENU_VISIBLE / 2);

        if (startIndex < 0) {
            startIndex = 0;
        }

        if (startIndex + MENU_VISIBLE > optionCount) {
            startIndex = optionCount - MENU_VISIBLE;
        }
    }

    endIndex = startIndex + MENU_VISIBLE;

    if (endIndex > optionCount) {
        endIndex = optionCount;
    }

    visibleCount = endIndex - startIndex;

    NoahMenuDrawList_AddRectangle(
        list,
        MENU_X,
        MENU_Y,
        MENU_WIDTH,
        MENU_HEIGHT,
        COLOUR_PANEL
    );

    NoahMenuDrawList_AddOutline(
        list,
        MENU_X,
        MENU_Y,
        MENU_WIDTH,
        MENU_HEIGHT,
        2.0f,
        COLOUR_CYAN
    );

    NoahMenuDrawList_AddRectangle(
        list,
        MENU_X + 2.0f,
        MENU_Y + 2.0f,
        MENU_WIDTH - 4.0f,
        MENU_HEADER_H,
        COLOUR_HEADER
    );

    NoahMenuDrawList_AddText(
        list,
        "Noah's Modz",
        MENU_TEXT_X,
        MENU_Y + 22.0f,
        0.55f,
        COLOUR_WHITE
    );

    NoahMenuDrawList_AddText(
        list,
        "( Story Mode Only )",
        MENU_TEXT_X,
        MENU_Y + 49.0f,
        0.30f,
        COLOUR_MUTED
    );

    if (pageName != 0) {
        NoahMenuDrawList_AddText(
            list,
            pageName,
            MENU_TEXT_X,
            MENU_Y + 100.0f,
            0.40f,
            COLOUR_CYAN
        );
    }

    if (optionCount > 0) {
        snprintf(
            pageCounter,
            sizeof(pageCounter),
            "%d / %d",
            selectedIndex + 1,
            optionCount
        );

        NoahMenuDrawList_AddText(
            list,
            pageCounter,
            MENU_X + MENU_WIDTH - 95.0f,
            MENU_Y + 100.0f,
            0.30f,
            COLOUR_MUTED
        );
    }

    NoahMenuDrawList_AddRectangle(
        list,
        MENU_X + 18.0f,
        MENU_Y + 174.0f,
        MENU_WIDTH - 36.0f,
        1.0f,
        COLOUR_DIVIDER
    );

    for (i = startIndex; i < endIndex; i++) {
        rowY = MENU_LIST_Y +
            ((float)(i - startIndex) * MENU_ROW_H);

        if (i == selectedIndex) {
            NoahMenuDrawList_AddRectangle(
                list,
                MENU_X + 12.0f,
                rowY - 5.0f,
                MENU_WIDTH - 24.0f,
                MENU_ROW_H - 2.0f,
                COLOUR_SELECTED
            );

            NoahMenuDrawList_AddOutline(
                list,
                MENU_X + 12.0f,
                rowY - 5.0f,
                MENU_WIDTH - 24.0f,
                MENU_ROW_H - 2.0f,
                1.0f,
                COLOUR_CYAN
            );
        }

        if (options != 0 && options[i] != 0) {
            NoahMenuDrawList_AddText(
                list,
                options[i],
                MENU_TEXT_X,
                rowY + 7.0f,
                0.34f,
                i == selectedIndex
                    ? COLOUR_WHITE
                    : COLOUR_MUTED
            );
        }
    }

    if (startIndex > 0) {
        NoahMenuDrawList_AddText(
            list,
            "^ MORE ABOVE",
            MENU_TEXT_X,
            MENU_LIST_Y - 18.0f,
            0.22f,
            COLOUR_MUTED
        );
    }

    if (endIndex < optionCount) {
        NoahMenuDrawList_AddText(
            list,
            "v MORE BELOW",
            MENU_TEXT_X,
            MENU_LIST_Y + (visibleCount * MENU_ROW_H),
            0.22f,
            COLOUR_MUTED
        );
    }

    NoahMenuDrawList_AddRectangle(
        list,
        MENU_X + 18.0f,
        MENU_Y + MENU_HEIGHT - 42.0f,
        MENU_WIDTH - 36.0f,
        1.0f,
        COLOUR_DIVIDER
    );

    NoahMenuDrawList_AddText(
        list,
        "X SELECT     O BACK",
        MENU_TEXT_X,
        MENU_Y + MENU_HEIGHT - 27.0f,
        0.27f,
        COLOUR_MUTED
    );
}
