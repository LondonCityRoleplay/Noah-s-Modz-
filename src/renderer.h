#pragma once

#include <string>
#include "menu.h"

namespace NoahsModz {

struct ScreenSize {
    float width = 1920.0f;
    float height = 1080.0f;
};

struct Rectangle {
    float x = 0.0f;
    float y = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
};

class Renderer {
public:
    void Initialize(float screenWidth, float screenHeight);

    void BeginFrame();
    void DrawMenu(const Menu& menu);
    void EndFrame();

    void DrawGlassPanel(
        const Rectangle& bounds,
        unsigned int background,
        unsigned int border
    );

    void DrawText(
        const std::string& text,
        float x,
        float y,
        float scale,
        unsigned int color
    );

    void DrawRectangle(
        const Rectangle& bounds,
        unsigned int color
    );

    void DrawOutline(
        const Rectangle& bounds,
        unsigned int color,
        float thickness
    );

    const ScreenSize& GetScreenSize() const;

private:
    ScreenSize screen;
    bool initialized = false;

    Rectangle GetMenuBounds() const;
    void DrawHeader(const Rectangle& bounds, const Menu& menu);
    void DrawOptions(const Rectangle& bounds, const Menu& menu);
    std::string GetPageTitle(MenuPage page) const;
};

}
