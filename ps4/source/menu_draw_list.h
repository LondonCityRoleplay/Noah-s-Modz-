
#ifndef NOAHS_MODZ_MENU_DRAW_LIST_H
#define NOAHS_MODZ_MENU_DRAW_LIST_H

#include <stdint.h>

#define NOAH_MENU_MAX_COMMANDS 128
#define NOAH_MENU_TEXT_LENGTH 64

typedef enum NoahMenuDrawType {
    NOAH_DRAW_RECTANGLE = 1,
    NOAH_DRAW_OUTLINE = 2,
    NOAH_DRAW_TEXT = 3
} NoahMenuDrawType;

typedef struct NoahMenuDrawCommand {
    uint32_t type;
    float x;
    float y;
    float width;
    float height;
    float scale;
    float thickness;
    uint32_t colour;
    char text[NOAH_MENU_TEXT_LENGTH];
} NoahMenuDrawCommand;

typedef struct NoahMenuDrawList {
    uint32_t count;
    uint32_t frame;
    NoahMenuDrawCommand commands[NOAH_MENU_MAX_COMMANDS];
} NoahMenuDrawList;

void NoahMenuDrawList_Reset(NoahMenuDrawList *list);
int NoahMenuDrawList_AddRectangle(
    NoahMenuDrawList *list,
    float x,
    float y,
    float width,
    float height,
    uint32_t colour
);
int NoahMenuDrawList_AddOutline(
    NoahMenuDrawList *list,
    float x,
    float y,
    float width,
    float height,
    float thickness,
    uint32_t colour
);
int NoahMenuDrawList_AddText(
    NoahMenuDrawList *list,
    const char *text,
    float x,
    float y,
    float scale,
    uint32_t colour
);

#endif
