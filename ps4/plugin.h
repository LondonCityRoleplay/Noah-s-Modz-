#pragma once

namespace NoahsModz::PS4 {

struct PluginInfo {
    const char* name;
    const char* version;
    const char* gameTitleId;
    const char* gameMode;
};

class Plugin {
public:
    bool Initialize();
    void Update();
    void Shutdown();

    bool IsInitialized() const;

    const PluginInfo& GetInfo() const;

private:
    bool initialized = false;

    PluginInfo info{
        "Noah's Modz",
        "0.1.0",
        "CUSA00411",
        "Story Mode Only"
    };
};

}
