#include <Geode/Enums.hpp>
#include <Geode/binding/RingObject.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include "../includes.hpp"

import StateManager;
static auto& sm = StateManager::get();

class $modify(ScarletPlayerObject, PlayerObject) {
    void spawnPortalCircle(ccColor3B color, float startRadius) {
        if(!sm.noEffect)
            PlayerObject::spawnPortalCircle(color, startRadius);
    }

    void propellPlayer(float yVelocity, bool noEffects, int objectType) {
        if(objectType == 10) {
            if(!sm.clickedJumpPad && sm.clickGravityPads) {
                GJBaseGameLayer::get()->queueButton(
                    static_cast<int>(PlayerButton::Jump), true,
                    this->m_isSecondPlayer ^ GameManager::sharedState()->getGameVariable(
                        GameVar::Flip2PlayerControls
                    ), 0.0
                );
                GJBaseGameLayer::get()->queueButton(
                    static_cast<int>(PlayerButton::Jump), false,
                    this->m_isSecondPlayer ^ GameManager::sharedState()->getGameVariable(
                        GameVar::Flip2PlayerControls
                    ), 0.0
                );
                sm.clickedJumpPad = true;
            }
        }
        PlayerObject::propellPlayer(yVelocity, noEffects, objectType);
    }

    void bumpPlayer(float bumpMod, int objectType, bool noEffects, GameObject* object) {
        if(objectType == 9 || objectType == 8 || objectType == 34) {
            if(!sm.clickedJumpPad && sm.clickJumpPads) {
                GJBaseGameLayer::get()->queueButton(
                    static_cast<int>(PlayerButton::Jump), true,
                    this->m_isSecondPlayer ^ GameManager::sharedState()->getGameVariable(
                        GameVar::Flip2PlayerControls
                    ), 0.0
                );
                GJBaseGameLayer::get()->queueButton(
                    static_cast<int>(PlayerButton::Jump), false,
                    this->m_isSecondPlayer ^ GameManager::sharedState()->getGameVariable(
                        GameVar::Flip2PlayerControls
                    ), 0.0
                );
                sm.clickedJumpPad = true;
            }
        }
        PlayerObject::bumpPlayer(bumpMod, objectType, noEffects, object);
    }

    void playDeathEffect() {
        if(!sm.noDeathEffect)
            PlayerObject::playDeathEffect();
    }

    void startDashing(DashRingObject* object) {
        static int lastOrb;

        if(sm.noEffect || (sm.optimizeStackedOrbs && sm.optimizeStartDashing && object && lastOrb == object->
            m_objectID)) {
            auto og             = this->m_playEffects;
            this->m_playEffects = false;
            PlayerObject::startDashing(object);
            this->m_playEffects = og;
        } else PlayerObject::startDashing(object);
        sm.optimizeStartDashing = true;
        if(object)
            lastOrb = object->m_objectID;
    }

    void stopDashing() {
        if(sm.noEffect || (sm.optimizeStackedOrbs && sm.optimizeStopDashing)) {
            auto og                     = this->m_maybeReducedEffects;
            this->m_maybeReducedEffects = true;
            PlayerObject::stopDashing();
            this->m_maybeReducedEffects = og;
        } else PlayerObject::stopDashing();
        sm.optimizeStopDashing = true;
    }

    void playSpiderDashEffect(CCPoint from, CCPoint to) {
        if(!sm.noEffect)
            PlayerObject::playSpiderDashEffect(from, to);
    }
};
