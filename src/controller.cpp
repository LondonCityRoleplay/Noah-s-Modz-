#include "controller.h"

namespace NoahsModz {

void Controller::Initialize() {
    input.Initialize();
    initialized = true;
}

void Controller::Update() {
    if (!initialized) {
        return;
    }

    input.Update();
}

const Input& Controller::GetInput() const {
    return input;
}

void Controller::SetButtonState(Button button, bool pressed) {
    if (!initialized) {
        return;
    }

    input.SetButtonState(button, pressed);
}

}
