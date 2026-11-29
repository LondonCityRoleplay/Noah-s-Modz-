
#pragma once

#include <string>
#include <vector>
#include <cstddef>

namespace NoahsModz {

enum class MenuPage {
    Main,
    Player,
    Weapons,
    Vehicles,
    Teleport,
    World,
    Time,
    Weather,
    Misc,
    Settings
};

enum class MenuAction {
    None,
    Toggle,
    Submenu,
    Back
};

struct MenuOption {
    std::string name;
    std::string description;
    MenuAction action = MenuAction::None;
    bool enabled = false;
    bool available = false;
};

struct MenuState {
    MenuPage currentPage = MenuPage::Main;
    std::size_t selectedIndex = 0;
    bool visible = true;
    bool initialized = false;
};

struct MenuTheme {
    unsigned int background = 0xCC101820;
    unsigned int border = 0xFF379BFF;
    unsigned int highlight = 0xFF087CFF;
    unsigned int text = 0xFFFFFFFF;
    unsigned int secondaryText = 0xFF91CAFF;
    unsigned int enabled = 0xFF69FFA5;
};

class Menu {
public:
    Menu();

    void Initialize();
    void Open();
    void Close();
    void ToggleVisibility();

    void NavigateUp();
    void NavigateDown();
    void Select();
    void Back();

    MenuPage GetCurrentPage() const;
    const MenuState& GetState() const;
    const MenuTheme& GetTheme() const;

    const std::vector<MenuOption>& GetOptions() const;

private:
    MenuState state;
    MenuTheme theme;

    std::vector<MenuOption> options;
    std::vector<MenuPage> pageHistory;

    void LoadPage(MenuPage page);
    void LoadMainMenu();
    void ResetSelection();
};

}
