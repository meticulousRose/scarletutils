#include <Geode/modify/CCParticleSystem.hpp>
#include "../includes.hpp"

import StateManager;
static auto& sm = StateManager::get();

class $modify(ScarletCCParticleSystem, CCParticleSystem) {
    void update(float dt) {
        CCParticleSystem::update(dt);
        if(sm.noEffect)
            this->setVisible(false);
    }
};
