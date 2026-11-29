#ifndef NOAHS_MODZ_MENU_RENDER_H
#define NOAHS_MODZ_MENU_RENDER_H

#include "menu_draw_list.h"

void NoahMenuRender_Build(
    NoahMenuDrawList *list,
    const char *pageName,
    const char **options,
    int optionCount,
    int selectedIndex
);

#endif
