#pragma once

#include "input.h"

namespace NoahsModz {

class Controller {
public:
    void Initialize();
    void Update();

    const Input& GetInput() const;

    void SetButtonState(Button button, bool pressed);

private:
    Input input;
    bool initialized = false;
};

}
