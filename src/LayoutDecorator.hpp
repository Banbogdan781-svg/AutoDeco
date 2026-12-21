#pragma once

#include <Geode/Geode.hpp>
#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

using namespace geode::prelude;

namespace autobuild {

enum class DecoTheme {
    Slaughterhouse,
    Bloodbath,
    Neon,
    Cyber,
    Hell,
    Ice,
    Default
};

struct ThemeConfig {
    DecoTheme theme;
    const char* label;
    ccColor3B bgColor;
    ccColor3B groundColor;
    ccColor3B primaryDeco;
    ccColor3B secondaryDeco;
    int accentObjId;
    int spikeObjId;
    bool addSpikes;
    bool addPulseTriggers;
};

struct DecoResult {
    std::string themeName;
    int scannedObjects = 0;
    int placedObjects = 0;
};

std::string toLower(std::string s);
ThemeConfig parsePromptTheme(const std::string& rawPrompt);
DecoResult decorateLayout(LevelEditorLayer* editorLayer, const std::string& prompt);

} // namespace autobuild
