#include <Geode/modify/EffectGameObject.hpp>
#include "../includes.hpp"

import StateManager;
static auto& sm = StateManager::get();

class $modify(ScarletEffectGameObject, EffectGameObject) {
    void playTriggerEffect() {
        if(!sm.noEffect)
            EffectGameObject::playTriggerEffect();
    }
};
