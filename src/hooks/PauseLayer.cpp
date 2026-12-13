#include <Geode/modify/PauseLayer.hpp>
#include "imgui-cocos.hpp"
#include "../includes.hpp"

class $modify(ScarletUtilsPauseLayerHook, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        const auto rightButtonMenu = this->getChildByIDRecursive("right-button-menu");
        if(!rightButtonMenu) return;

        const auto sprite = CCSprite::create("logo-button.png"_spr);

        auto btn = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(ScarletUtilsPauseLayerHook::onButton)
        );
        btn->setID("scarlet-utils-button"_spr);

        sprite->setScale(0.825f);
        rightButtonMenu->addChild(btn);
        rightButtonMenu->updateLayout();
    }

    void onButton(CCObject* sender) {
        ImGuiCocos::get().toggle();
    }
};
