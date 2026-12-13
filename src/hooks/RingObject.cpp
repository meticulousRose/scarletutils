#include <Geode/modify/RingObject.hpp>
#include "../includes.hpp"

import StateManager;
static auto& sm = StateManager::get();

class $modify(ScarletUtilsRingObjectHook, RingObject) {
    void spawnCircle() {
        static int lastOrb;
        if(!sm.noEffect || !(sm.optimizeStackedOrbs && sm.optimizeRingJump && lastOrb == this->m_objectID))
            RingObject::spawnCircle();
        sm.optimizeRingJump = true;
        lastOrb             = this->m_objectID;
    }
};
