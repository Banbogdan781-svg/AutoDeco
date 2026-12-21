#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include "AutoBuildPopup.hpp"
#include "GeminiIcon.hpp"

using namespace geode::prelude;

class $modify(AutoBuildEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        auto trashBtn = this->m_trashBtn;
        if (!trashBtn)
            return true;

        auto menu = trashBtn->getParent();
        if (!menu)
            return true;

        auto bg = CCDrawNode::create();
        bg->drawDot({ 14.f, 14.f }, 13.f, { 0.10f, 0.11f, 0.16f, 0.92f });
        bg->setContentSize({ 28.f, 28.f });
        bg->setAnchorPoint({ 0.5f, 0.5f });

        auto* sparkle = autobuild::createGeminiSparkleIcon(10.5f);
        sparkle->setPosition({ 14.f, 14.f });
        bg->addChild(sparkle);

        auto autoBuildBtn = CCMenuItemSpriteExtra::create(
            bg,
            this,
            menu_selector(AutoBuildEditorUI::onOpenAutoBuild)
        );
        autoBuildBtn->setID("autobuild-btn"_spr);

        auto trashPos = trashBtn->getPosition();
        autoBuildBtn->setPosition({ trashPos.x, trashPos.y - 36.f });

        menu->addChild(autoBuildBtn);
        return true;
    }

    void onOpenAutoBuild(CCObject*) {
        AutoBuildPopup::create()->show();
    }
};
