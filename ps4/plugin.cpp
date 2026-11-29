#include "plugin.h"

namespace NoahsModz::PS4 {

bool Plugin::Initialize() {
    if (initialized) {
        return true;
    }

    initialized = true;
    return true;
}

void Plugin::Update() {
    if (!initialized) {
        return;
    }

    // PS4-specific plugin integration will be added here.
}

void Plugin::Shutdown() {
    if (!initialized) {
        return;
    }

    initialized = false;
}

bool Plugin::IsInitialized() const {
    return initialized;
}

const PluginInfo& Plugin::GetInfo() const {
    return info;
}

}
