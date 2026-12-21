#pragma once

#include <Geode/Geode.hpp>
#include <Geode/ui/TextInput.hpp>

using namespace geode::prelude;

class AutoBuildPopup : public geode::Popup<> {
protected:
    TextInput* m_promptInput = nullptr;
    CCLabelBMFont* m_statusLabel = nullptr;

    bool setup() override;
    void onDecorate(CCObject*);
    void onQuickStyle(CCObject* sender);

public:
    static AutoBuildPopup* create();
};