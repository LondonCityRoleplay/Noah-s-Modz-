
#include "menu_draw_list.h"

#include <stddef.h>
#include <string.h>

void NoahMenuDrawList_Reset(NoahMenuDrawList *list)
{
    if (list == NULL) {
        return;
    }

    list->count = 0;
    list->frame++;

    memset(
        list->commands,
        0,
        sizeof(list->commands)
    );
}

static NoahMenuDrawCommand *NoahMenuDrawList_Add(
    NoahMenuDrawList *list,
    NoahMenuDrawType type
)
{
    NoahMenuDrawCommand *command;

    if (list == NULL) {
        return NULL;
    }

    if (list->count >= NOAH_MENU_MAX_COMMANDS) {
        return NULL;
    }

    command = &list->commands[list->count];

    memset(command, 0, sizeof(*command));

    command->type = (uint32_t)type;
    list->count++;

    return command;
}

int NoahMenuDrawList_AddRectangle(
    NoahMenuDrawList *list,
    float x,
    float y,
    float width,
    float height,
    uint32_t colour
)
{
    NoahMenuDrawCommand *command;

    command = NoahMenuDrawList_Add(
        list,
        NOAH_DRAW_RECTANGLE
    );

    if (command == NULL) {
        return 0;
    }

    command->x = x;
    command->y = y;
    command->width = width;
    command->height = height;
    command->colour = colour;

    return 1;
}

int NoahMenuDrawList_AddOutline(
    NoahMenuDrawList *list,
    float x,
    float y,
    float width,
    float height,
    float thickness,
    uint32_t colour
)
{
    NoahMenuDrawCommand *command;

    command = NoahMenuDrawList_Add(
        list,
        NOAH_DRAW_OUTLINE
    );

    if (command == NULL) {
        return 0;
    }

    command->x = x;
    command->y = y;
    command->width = width;
    command->height = height;
    command->thickness = thickness;
    command->colour = colour;

    return 1;
}

int NoahMenuDrawList_AddText(
    NoahMenuDrawList *list,
    const char *text,
    float x,
    float y,
    float scale,
    uint32_t colour
)
{
    NoahMenuDrawCommand *command;

    if (text == NULL) {
        return 0;
    }

    command = NoahMenuDrawList_Add(
        list,
        NOAH_DRAW_TEXT
    );

    if (command == NULL) {
        return 0;
    }

    command->x = x;
    command->y = y;
    command->scale = scale;
    command->colour = colour;

    strncpy(
        command->text,
        text,
        NOAH_MENU_TEXT_LENGTH - 1
    );

    command->text[NOAH_MENU_TEXT_LENGTH - 1] = '\0';

    return 1;
}
