#include "renderer.h"

namespace NoahsModz {

void Renderer::Initialize(float screenWidth, float screenHeight) {
    screen.width = screenWidth;
    screen.height = screenHeight;
    initialized = true;
}

void Renderer::BeginFrame() {
    if (!initialized) {
        return;
    }
}

void Renderer::DrawMenu(const Menu& menu) {
    if (!initialized || !menu.GetState().visible) {
        return;
    }

    Rectangle bounds = GetMenuBounds();

    DrawGlassPanel(
        bounds,
        menu.GetTheme().background,
        menu.GetTheme().border
    );

    DrawHeader(bounds, menu);
    DrawOptions(bounds, menu);
}

void Renderer::EndFrame() {
    if (!initialized) {
        return;
    }
}

void Renderer::DrawGlassPanel(
    const Rectangle& bounds,
    unsigned int background,
    unsigned int border
) {
    DrawRectangle(bounds, background);
    DrawOutline(bounds, border, 2.0f);

    Rectangle innerBounds{
        bounds.x + 5.0f,
        bounds.y + 5.0f,
        bounds.width - 10.0f,
        bounds.height - 10.0f
    };

    DrawOutline(innerBounds, border, 1.0f);
}

void Renderer::DrawText(
    const std::string& text,
    float x,
    float y,
    float scale,
    unsigned int color
) {
    (void)text;
    (void)x;
    (void)y;
    (void)scale;
    (void)color;
}

void Renderer::DrawRectangle(
    const Rectangle& bounds,
    unsigned int color
) {
    (void)bounds;
    (void)color;
}

void Renderer::DrawOutline(
    const Rectangle& bounds,
    unsigned int color,
    float thickness
) {
    (void)bounds;
    (void)color;
    (void)thickness;
}

const ScreenSize& Renderer::GetScreenSize() const {
    return screen;
}

Rectangle Renderer::GetMenuBounds() const {
    Rectangle bounds;

    bounds.width = 520.0f;
    bounds.height = 650.0f;
    bounds.x = (screen.width - bounds.width) / 2.0f;
    bounds.y = (screen.height - bounds.height) / 2.0f;

    return bounds;
}

void Renderer::DrawHeader(
    const Rectangle& bounds,
    const Menu& menu
) {
    const MenuTheme& theme = menu.GetTheme();

    DrawText(
        "NOAH'S MODZ",
        bounds.x + 30.0f,
        bounds.y + 28.0f,
        1.5f,
        theme.text
    );

    DrawText(
        "( Story Mode Only )",
        bounds.x + 30.0f,
        bounds.y + 65.0f,
        0.85f,
        theme.secondaryText
    );

    DrawOutline(
        Rectangle{
            bounds.x + 20.0f,
            bounds.y + 105.0f,
            bounds.width - 40.0f,
            1.0f
        },
        theme.border,
        1.0f
    );

    DrawText(
        GetPageTitle(menu.GetCurrentPage()),
        bounds.x + 30.0f,
        bounds.y + 125.0f,
        1.0f,
        theme.secondaryText
    );
}

void Renderer::DrawOptions(
    const Rectangle& bounds,
    const Menu& menu
) {
    const auto& options = menu.GetOptions();
    const auto& state = menu.GetState();
    const auto& theme = menu.GetTheme();

    const float startY = bounds.y + 165.0f;
    const float rowHeight = 48.0f;

    for (std::size_t i = 0; i < options.size(); ++i) {
        float rowY = startY + (static_cast<float>(i) * rowHeight);

        Rectangle row{
            bounds.x + 20.0f,
            rowY,
            bounds.width - 40.0f,
            rowHeight - 4.0f
        };

        if (i == state.selectedIndex) {
            DrawGlassPanel(
                row,
                theme.highlight,
                theme.border
            );
        }

        unsigned int textColor = options[i].available
            ? theme.text
            : theme.secondaryText;

        DrawText(
            options[i].name,
            row.x + 18.0f,
            row.y + 12.0f,
            0.9f,
            textColor
        );

        if (options[i].available && options[i].action == MenuAction::Toggle) {
            DrawText(
                options[i].enabled ? "ON" : "OFF",
                row.x + row.width - 55.0f,
                row.y + 12.0f,
                0.8f,
                options[i].enabled ? theme.enabled : theme.secondaryText
            );
        }
    }

    DrawText(
        "D-PAD: NAVIGATE    X: SELECT    O: BACK",
        bounds.x + 25.0f,
        bounds.y + bounds.height - 35.0f,
        0.65f,
        theme.secondaryText
    );
}

std::string Renderer::GetPageTitle(MenuPage page) const {
    switch (page) {
        case MenuPage::Main: return "MAIN MENU";
        case MenuPage::Player: return "PLAYER";
        case MenuPage::Weapons: return "WEAPONS";
        case MenuPage::Vehicles: return "VEHICLES";
        case MenuPage::Teleport: return "TELEPORT";
        case MenuPage::World: return "WORLD";
        case MenuPage::Time: return "TIME";
        case MenuPage::Weather: return "WEATHER";
        case MenuPage::Misc: return "MISC";
        case MenuPage::Settings: return "SETTINGS";
    }

    return "NOAH'S MODZ";
}

}
