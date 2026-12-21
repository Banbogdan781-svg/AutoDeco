#include "AutoBuildPopup.hpp"
#include "LayoutDecorator.hpp"

AutoBuildPopup* AutoBuildPopup::create() {
    auto ret = new AutoBuildPopup();
    if (ret && ret->initAnchored(380.f, 235.f)) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool AutoBuildPopup::setup() {
    this->setTitle("AutoBuild AI Decorator");

    auto winSize = m_mainLayer->getContentSize();
    float centerX = winSize.width / 2.f;

    // Subtitle instruction
    auto subtitle = CCLabelBMFont::create(
        "Describe how you want to decorate your layout:",
        "chatFont.fnt"
    );
    subtitle->setScale(0.75f);
    subtitle->setPosition({ centerX, winSize.height - 58.f });
    m_mainLayer->addChild(subtitle);

    // Roblox-style prompt textbox
    m_promptInput = TextInput::create(320.f, "e.g. slaughterhouse deco, neon, hell, ice...");
    m_promptInput->setPosition({ centerX, winSize.height - 92.f });
    m_promptInput->setMaxCharCount(120);
    m_mainLayer->addChild(m_promptInput);

    // Quick style preset buttons
    auto presetsMenu = CCMenu::create();
    presetsMenu->setPosition({ centerX, winSize.height - 130.f });

    const char* presets[] = { "Slaughterhouse", "Neon", "Hell", "Ice" };
    float startX = -120.f;
    float spacing = 80.f;

    for (int i = 0; i < 4; i++) {
        auto spr = ButtonSprite::create(
            presets[i],
            64,
            true,
            "bigFont.fnt",
            "GJ_button_04.png",
            22.f,
            0.4f
        );
        spr->setScale(0.72f);

        auto btn = CCMenuItemSpriteExtra::create(
            spr,
            this,
            menu_selector(AutoBuildPopup::onQuickStyle)
        );
        btn->setUserObject(CCString::create(presets[i]));
        btn->setPosition({ startX + (i * spacing), 0.f });
        presetsMenu->addChild(btn);
    }
    m_mainLayer->addChild(presetsMenu);

    // Status label
    m_statusLabel = CCLabelBMFont::create(
        "No API key required — scans current level objects.",
        "chatFont.fnt"
    );
    m_statusLabel->setScale(0.62f);
    m_statusLabel->setColor({ 200, 200, 200 });
    m_statusLabel->setPosition({ centerX, 66.f });
    m_mainLayer->addChild(m_statusLabel);

    // Main Decorate button
    auto decorateSpr = ButtonSprite::create(
        "Decorate Layout",
        130,
        true,
        "bigFont.fnt",
        "GJ_button_01.png",
        30.f,
        0.65f
    );
    auto decorateBtn = CCMenuItemSpriteExtra::create(
        decorateSpr,
        this,
        menu_selector(AutoBuildPopup::onDecorate)
    );
    auto actionMenu = CCMenu::createWithItem(decorateBtn);
    actionMenu->setPosition({ centerX, 34.f });
    m_mainLayer->addChild(actionMenu);

    return true;
}

void AutoBuildPopup::onQuickStyle(CCObject* sender) {
    auto btn = static_cast<CCMenuItemSpriteExtra*>(sender);
    if (!btn) return;

    auto strObj = static_cast<CCString*>(btn->getUserObject());
    if (strObj && m_promptInput) {
        m_promptInput->setString(strObj->getCString());
    }
}

void AutoBuildPopup::onDecorate(CCObject*) {
    auto editorLayer = LevelEditorLayer::get();
    if (!editorLayer) {
        if (m_statusLabel) {
            m_statusLabel->setString("Error: Open the level editor first.");
            m_statusLabel->setColor({ 255, 100, 100 });
        }
        return;
    }

    std::string prompt = m_promptInput ? m_promptInput->getString() : "";
    if (prompt.empty()) {
        prompt = "modern dark";
    }

    auto result = autobuild::decorateLayout(editorLayer, prompt);

    if (m_statusLabel) {
        m_statusLabel->setString(
            fmt::format(
                "Applied {}! Scanned {} objs, placed {} deco.",
                result.themeName,
                result.scannedObjects,
                result.placedObjects
            ).c_str()
        );
        m_statusLabel->setColor({ 120, 255, 140 });
    }
}