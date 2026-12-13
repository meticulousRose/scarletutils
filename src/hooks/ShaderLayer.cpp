#include "../includes.hpp"
#include <Geode/modify/ShaderLayer.hpp>

import StateManager;
static auto& sm = StateManager::get();

class $modify(ScarletShaderLayer, ShaderLayer) {
    void performCalculations() {
        if(!sm.layoutMode)
            ShaderLayer::performCalculations();
    }
};
