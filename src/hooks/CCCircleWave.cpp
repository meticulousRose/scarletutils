#include <Geode/modify/CCCircleWave.hpp>
#include "../includes.hpp"

import StateManager;
static auto& sm = StateManager::get();

class $modify(ScarletCCCircleWave, CCCircleWave) {
    void draw() {
        if(!sm.noEffect)
            CCCircleWave::draw();
    }
};
