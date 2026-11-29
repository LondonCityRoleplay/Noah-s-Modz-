#include "input.h"

namespace NoahsModz {

void Input::Initialize() {
    for (int i = 0; i < ButtonCount; ++i) {
        currentState[i] = false;
        previousState[i] = false;
    }
}

void Input::Update() {
    for (int i = 0; i < ButtonCount; ++i) {
        previousState[i] = currentState[i];
    }
}

bool Input::IsPressed(Button button) const {
    int index = GetButtonIndex(button);

    if (index < 0) {
        return false;
    }

    return currentState[index] && !previousState[index];
}

bool Input::IsHeld(Button button) const {
    int index = GetButtonIndex(button);

    if (index < 0) {
        return false;
    }

    return currentState[index];
}

bool Input::IsReleased(Button button) const {
    int index = GetButtonIndex(button);

    if (index < 0) {
        return false;
    }

    return !currentState[index] && previousState[index];
}

void Input::SetButtonState(Button button, bool pressed) {
    int index = GetButtonIndex(button);

    if (index < 0) {
        return;
    }

    currentState[index] = pressed;
}

int Input::GetButtonIndex(Button button) const {
    int index = static_cast<int>(button);

    if (index <= 0 || index >= ButtonCount) {
        return -1;
    }

    return index;
}

}
