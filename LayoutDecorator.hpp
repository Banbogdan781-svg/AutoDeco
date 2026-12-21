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

inline std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return s;
}

inline ThemeConfig parsePromptTheme(const std::string& rawPrompt) {
    std::string p = toLower(rawPrompt);

    if (p.find("slaughter") != std::string::npos || p.find("sh ") != std::string::npos || p.find("red hell") != std::string::npos) {
        return {
            DecoTheme::Slaughterhouse,
            "Slaughterhouse",
            { 28, 4, 6 },
            { 18, 2, 4 },
            { 190, 12, 24 },
            { 255, 55, 40 },
            1889,
            1716,
            true,
            true
        };
    }
    if (p.find("blood") != std::string::npos || p.find("crimson") != std::string::npos) {
        return {
            DecoTheme::Bloodbath,
            "Bloodbath",
            { 42, 6, 8 },
            { 26, 4, 6 },
            { 220, 20, 30 },
            { 255, 110, 60 },
            1889,
            1716,
            true,
            true
        };
    }
    if (p.find("neon") != std::string::npos || p.find("glow") != std::string::npos || p.find("synth") != std::string::npos) {
        return {
            DecoTheme::Neon,
            "Neon",
            { 10, 10, 28 },
            { 16, 12, 40 },
            { 0, 245, 255 },
            { 255, 30, 190 },
            1889,
            1716,
            false,
            true
        };
    }
    if (p.find("cyber") != std::string::npos || p.find("tech") != std::string::npos || p.find("future") != std::string::npos) {
        return {
            DecoTheme::Cyber,
            "Cyber",
            { 8, 18, 24 },
            { 12, 26, 32 },
            { 40, 255, 170 },
            { 255, 210, 40 },
            1889,
            1716,
            false,
            false
        };
    }
    if (p.find("hell") != std::string::npos || p.find("fire") != std::string::npos || p.find("lava") != std::string::npos) {
        return {
            DecoTheme::Hell,
            "Hell",
            { 34, 10, 4 },
            { 24, 8, 4 },
            { 255, 95, 15 },
            { 255, 200, 50 },
            1889,
            1716,
            true,
            true
        };
    }
    if (p.find("ice") != std::string::npos || p.find("frost") != std::string::npos || p.find("snow") != std::string::npos) {
        return {
            DecoTheme::Ice,
            "Ice",
            { 10, 24, 42 },
            { 14, 34, 56 },
            { 150, 230, 255 },
            { 230, 248, 255 },
            1889,
            1716,
            false,
            false
        };
    }

    return {
        DecoTheme::Default,
        "Modern Dark",
        { 18, 18, 26 },
        { 12, 12, 18 },
        { 140, 160, 255 },
        { 255, 255, 255 },
        1889,
        1716,
        false,
        false
    };
}

inline DecoResult decorateLayout(LevelEditorLayer* editorLayer, const std::string& prompt) {
    DecoResult result;
    if (!editorLayer) return result;

    ThemeConfig cfg = parsePromptTheme(prompt);
    result.themeName = cfg.label;

    if (auto* state = editorLayer->m_levelSettings) {
        if (auto* bgEffect = state->m_effectManager) {
            (void)bgEffect;
        }
    }

    std::vector<GameObject*> layoutObjs;
    if (auto* objs = editorLayer->m_objects) {
        layoutObjs.reserve(objs->count());
        for (auto* obj : CCArrayExt<GameObject*>(objs)) {
            if (!obj) continue;
            if (obj->m_objectType == GameObjectType::Decoration) continue;
            layoutObjs.push_back(obj);
        }
    }

    result.scannedObjects = static_cast<int>(layoutObjs.size());

    for (auto* obj : layoutObjs) {
        auto pos = obj->getPosition();
        float scale = obj->getScale();
        int z = obj->getZOrder();

        obj->setColor(cfg.primaryDeco);

        auto* glow = editorLayer->createObject(cfg.accentObjId, pos, true);
        if (glow) {
            glow->setScale(scale * 1.2f);
            glow->setZOrder(z - 1);
            glow->setColor(cfg.secondaryDeco);
            result.placedObjects++;
        }

        if (cfg.addSpikes && (result.scannedObjects % 3 == 0 || obj->m_objectType == GameObjectType::Solid)) {
            auto* spike = editorLayer->createObject(cfg.spikeObjId, { pos.x, pos.y + 30.f * scale }, true);
            if (spike) {
                spike->setScale(scale * 0.65f);
                spike->setColor(cfg.primaryDeco);
                result.placedObjects++;
            }
        }
    }

    return result;
}

} // namespace autobuild