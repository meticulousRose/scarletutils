#include <Geode/modify/GJGroundLayer.hpp>
#include "../includes.hpp"

import StateManager;
static auto& sm = StateManager::get();

class $modify(ScarletGJGroundLayer, GJGroundLayer) {
    static GJGroundLayer* create(int groundID, int lineType) {
        if(sm.layoutMode) {
            groundID = 1;
            lineType = 1;
        }
        GJGroundLayer* ret = GJGroundLayer::create(groundID, lineType);

        return ret;
    }
};
