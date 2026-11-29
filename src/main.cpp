#include "menu.h"
#include "input.h"
#include "controller.h"
#include "renderer.h"

namespace NoahsModz {

class NoahsModzApp {
public:
    void Initialize() {
        menu.Initialize();
        controller.Initialize();
        renderer.Initialize(1920.0f, 1080.0f);

        running = true;
    }

    void Update() {
        if (!running) {
            return;
        }

        controller.Update();

        const Input& input = controller.GetInput();

        if (input.IsPressed(Button::Up)) {
            menu.NavigateUp();
        }

        if (input.IsPressed(Button::Down)) {
            menu.NavigateDown();
        }

        if (input.IsPressed(Button::Cross)) {
            menu.Select();
        }

        if (input.IsPressed(Button::Circle)) {
            menu.Back();
        }

        if (input.IsPressed(Button::Options)) {
            menu.ToggleVisibility();
        }
    }

    void Render() {
        if (!running) {
            return;
        }

        renderer.BeginFrame();
        renderer.DrawMenu(menu);
        renderer.EndFrame();
    }

    void Shutdown() {
        running = false;
        menu.Close();
    }

private:
    Menu menu;
    Controller controller;
    Renderer renderer;

    bool running = false;
};

}

int main() {
    NoahsModz::NoahsModzApp app;

    app.Initialize();

    while (true) {
        app.Update();
        app.Render();
    }

    app.Shutdown();

    return 0;
}
