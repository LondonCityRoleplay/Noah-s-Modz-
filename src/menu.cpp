#include "menu.h"

namespace NoahsModz {

Menu::Menu() {
    Initialize();
}

void Menu::Initialize() {
    state = MenuState{};
    state.initialized = true;
    state.visible = true;

    pageHistory.clear();
    LoadMainMenu();
}

void Menu::Open() {
    state.visible = true;
}

void Menu::Close() {
    state.visible = false;
}

void Menu::ToggleVisibility() {
    state.visible = !state.visible;
}

void Menu::NavigateUp() {
    if (options.empty()) {
        return;
    }

    if (state.selectedIndex == 0) {
        state.selectedIndex = options.size() - 1;
    } else {
        --state.selectedIndex;
    }
}

void Menu::NavigateDown() {
    if (options.empty()) {
        return;
    }

    state.selectedIndex = (state.selectedIndex + 1) % options.size();
}

void Menu::Select() {
    if (options.empty() || state.selectedIndex >= options.size()) {
        return;
    }

    const MenuOption& selected = options[state.selectedIndex];

    if (state.currentPage == MenuPage::Main &&
        selected.action == MenuAction::Submenu) {

        MenuPage targetPage = MenuPage::Main;

        switch (state.selectedIndex) {
            case 0: targetPage = MenuPage::Player; break;
            case 1: targetPage = MenuPage::Weapons; break;
            case 2: targetPage = MenuPage::Vehicles; break;
            case 3: targetPage = MenuPage::Teleport; break;
            case 4: targetPage = MenuPage::World; break;
            case 5: targetPage = MenuPage::Time; break;
            case 6: targetPage = MenuPage::Weather; break;
            case 7: targetPage = MenuPage::Misc; break;
            case 8: targetPage = MenuPage::Settings; break;
            default: return;
        }

        pageHistory.push_back(state.currentPage);
        LoadPage(targetPage);
    }
}

void Menu::Back() {
    if (!pageHistory.empty()) {
        MenuPage previousPage = pageHistory.back();
        pageHistory.pop_back();
        LoadPage(previousPage);
        return;
    }

    Close();
}

MenuPage Menu::GetCurrentPage() const {
    return state.currentPage;
}

const MenuState& Menu::GetState() const {
    return state;
}

const MenuTheme& Menu::GetTheme() const {
    return theme;
}

const std::vector<MenuOption>& Menu::GetOptions() const {
    return options;
}

void Menu::LoadPage(MenuPage page) {
    if (page == MenuPage::Main) {
        LoadMainMenu();
        return;
    }

    state.currentPage = page;
    options.clear();

    switch (page) {
        case MenuPage::Player:
            options = {
                {"God Mode", "Player invincibility", MenuAction::None, false, false},
                {"Never Wanted", "Disable wanted level", MenuAction::None, false, false},
                {"Infinite Stamina", "Prevent stamina depletion", MenuAction::None, false, false},
                {"Super Jump", "Increase jump height", MenuAction::None, false, false},
                {"Fast Run", "Increase running speed", MenuAction::None, false, false},
                {"No Ragdoll", "Prevent player ragdoll", MenuAction::None, false, false},
                {"Max Health", "Restore player health", MenuAction::None, false, false}
            };
            break;

        case MenuPage::Weapons:
            options = {
                {"Infinite Ammo", "Prevent ammunition depletion", MenuAction::None, false, false},
                {"No Reload", "Remove weapon reload delay", MenuAction::None, false, false},
                {"Explosive Ammo", "Explosive ammunition option", MenuAction::None, false, false},
                {"Fire Ammo", "Incendiary ammunition option", MenuAction::None, false, false},
                {"Vehicle Rockets", "Vehicle weapon option", MenuAction::None, false, false},
                {"Weapon Loadout", "Manage available weapons", MenuAction::None, false, false}
            };
            break;

        case MenuPage::Vehicles:
            options = {
                {"Vehicle Spawner", "Choose a vehicle to spawn", MenuAction::None, false, false},
                {"Repair Vehicle", "Repair current vehicle", MenuAction::None, false, false},
                {"Vehicle God Mode", "Vehicle damage protection", MenuAction::None, false, false},
                {"Speed Boost", "Increase vehicle speed", MenuAction::None, false, false},
                {"Vehicle Colours", "Change vehicle paint", MenuAction::None, false, false},
                {"Personal Vehicle", "Manage current vehicle", MenuAction::None, false, false}
            };
            break;

        case MenuPage::Teleport:
            options = {
                {"Waypoint Teleport", "Teleport to map waypoint", MenuAction::None, false, false},
                {"Airport", "Teleport to the airport", MenuAction::None, false, false},
                {"Military Base", "Teleport to the military base", MenuAction::None, false, false},
                {"Mount Chiliad", "Teleport to Mount Chiliad", MenuAction::None, false, false},
                {"City Centre", "Teleport to the city centre", MenuAction::None, false, false},
                {"Custom Coordinates", "Enter a custom location", MenuAction::None, false, false}
            };
            break;

        case MenuPage::World:
            options = {
                {"Traffic Control", "Adjust traffic behaviour", MenuAction::None, false, false},
                {"Pedestrian Control", "Adjust pedestrian behaviour", MenuAction::None, false, false},
                {"Gravity", "Adjust world gravity", MenuAction::None, false, false},
                {"World Speed", "Adjust world movement speed", MenuAction::None, false, false},
                {"Clear Area", "Remove nearby world entities", MenuAction::None, false, false}
            };
            break;

        case MenuPage::Time:
            options = {
                {"Morning", "Set time to morning", MenuAction::None, false, false},
                {"Midday", "Set time to midday", MenuAction::None, false, false},
                {"Evening", "Set time to evening", MenuAction::None, false, false},
                {"Midnight", "Set time to midnight", MenuAction::None, false, false},
                {"Freeze Time", "Stop the in-game clock", MenuAction::None, false, false}
            };
            break;

        case MenuPage::Weather:
            options = {
                {"Sunny", "Set sunny weather", MenuAction::None, false, false},
                {"Clear", "Set clear weather", MenuAction::None, false, false},
                {"Cloudy", "Set cloudy weather", MenuAction::None, false, false},
                {"Rain", "Set rainy weather", MenuAction::None, false, false},
                {"Thunder", "Set thunder weather", MenuAction::None, false, false},
                {"Snow", "Set snowy weather", MenuAction::None, false, false}
            };
            break;

        case MenuPage::Misc:
            options = {
                {"Cash Options", "Story Mode cash options", MenuAction::None, false, false},
                {"Unlock Extras", "Manage unlockable extras", MenuAction::None, false, false},
                {"Map Options", "Map and marker options", MenuAction::None, false, false},
                {"Game Options", "Additional game settings", MenuAction::None, false, false}
            };
            break;

        case MenuPage::Settings:
            options = {
                {"Menu Position", "Change menu screen position", MenuAction::None, false, false},
                {"Menu Scale", "Adjust menu size", MenuAction::None, false, false},
                {"Sound", "Menu sound settings", MenuAction::None, false, false},
                {"Theme", "Noah's Modz visual theme", MenuAction::None, false, false},
                {"Reset Menu", "Restore default menu settings", MenuAction::None, false, false}
            };
            break;

        case MenuPage::Main:
            LoadMainMenu();
            return;
    }

    ResetSelection();
}

void Menu::LoadMainMenu() {
    state.currentPage = MenuPage::Main;

    options = {
        {"Player", "Player modifications", MenuAction::Submenu, false, false},
        {"Weapons", "Weapon modifications", MenuAction::Submenu, false, false},
        {"Vehicles", "Vehicle modifications", MenuAction::Submenu, false, false},
        {"Teleport", "Location and teleport options", MenuAction::Submenu, false, false},
        {"World", "World modifications", MenuAction::Submenu, false, false},
        {"Time", "In-game time settings", MenuAction::Submenu, false, false},
        {"Weather", "Weather settings", MenuAction::Submenu, false, false},
        {"Misc", "Miscellaneous options", MenuAction::Submenu, false, false},
        {"Settings", "Menu configuration", MenuAction::Submenu, false, false}
    };

    ResetSelection();
}

void Menu::ResetSelection() {
    state.selectedIndex = 0;
}

}
