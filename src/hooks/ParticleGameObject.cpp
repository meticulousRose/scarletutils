#include <Geode/modify/ParticleGameObject.hpp>
#include "../includes.hpp"

import StateManager;
static auto& sm = StateManager::get();

class $modify(ScarletParticleGameObject, ParticleGameObject) {
    void updateParticle() {
        ParticleGameObject::updateParticle();
        if(sm.noEffect)
            this->setVisible(false);
    }
};
