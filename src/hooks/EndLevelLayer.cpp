#include <Geode/modify/EndLevelLayer.hpp>
#include "../includes.hpp"

import StateManager;
static auto& sm = StateManager::get();

class $modify(ScarletEndLevelLayer, EndLevelLayer) {
    void showLayer(bool instant) {
        if(!sm.hideEndscreen)
            EndLevelLayer::showLayer(instant);
    }
};
