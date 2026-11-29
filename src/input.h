#pragma once

namespace NoahsModz {

enum class Button {
    None,
    Up,
    Down,
    Left,
    Right,
    Cross,
    Circle,
    Square,
    Triangle,
    L1,
    R1,
    L2,
    R2,
    Options,
    Touchpad
};

class Input {
public:
    void Initialize();

    void Update();

    bool IsPressed(Button button) const;
    bool IsHeld(Button button) const;
    bool IsReleased(Button button) const;

    void SetButtonState(Button button, bool pressed);

private:
    static constexpr int ButtonCount = 15;

    bool currentState[ButtonCount]{};
    bool previousState[ButtonCount]{};

    int GetButtonIndex(Button button) const;
};

}
