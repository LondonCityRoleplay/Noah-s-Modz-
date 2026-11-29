
#include "menu_render.h"

#define MENU_X          70.0f
#define MENU_Y          90.0f
#define MENU_WIDTH      460.0f
#define MENU_HEIGHT     540.0f
#define MENU_HEADER_H   76.0f
#define MENU_ROW_H      38.0f
#define MENU_TEXT_X     94.0f
#define MENU_FIRST_ROW  205.0f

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
    float rowY;

    if (list == 0) {
        return;
    }

    NoahMenuDrawList_Reset(list);

    if (optionCount < 0) {
        optionCount = 0;
    }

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

    NoahMenuDrawList_AddRectangle(
        list,
        MENU_X + 18.0f,
        MENU_Y + 174.0f,
        MENU_WIDTH - 36.0f,
        1.0f,
        COLOUR_DIVIDER
    );

    for (i = 0; i < optionCount; i++) {
        rowY = MENU_FIRST_ROW + ((float)i * MENU_ROW_H);

        if (rowY + MENU_ROW_H > MENU_Y + MENU_HEIGHT - 12.0f) {
            break;
        }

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
                i == selectedIndex ? COLOUR_WHITE : COLOUR_MUTED
            );
        }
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
