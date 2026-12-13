#include <Geode/Enums.hpp>
#include <Geode/binding/CheckpointObject.hpp>
#include <Geode/binding/GJBaseGameLayer.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/binding/PlayerButtonCommand.hpp>
#include <Geode/binding/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include "../includes.hpp"
#include "../updater/updater.hpp"
#include "Geode/DefaultInclude.hpp"

import StateManager;
static auto& sm = StateManager::get();

void runMaintainGravity() {
    auto bgl = GJBaseGameLayer::get();

    if(sm.maintainGravity) {
        bool p1maintain = bgl->m_player1->m_holdingButtons[1] != bgl->m_player1->m_isUpsideDown;
        bool p2maintain = bgl->m_player2->m_holdingButtons[1] != bgl->m_player2->m_isUpsideDown;

        bool p1holding = bgl->m_uiLayer->m_p1Jumping || bgl->m_uiLayer->m_p1TouchId != -1;
        bool p2holding = bgl->m_uiLayer->m_p2Jumping || bgl->m_uiLayer->m_p2TouchId != -1;

        if(GameManager::sharedState()->getGameVariable(GameVar::Flip2PlayerControls))
            std::swap(p1holding, p2holding);

        bgl->m_queuedButtons.clear();

        if((p1holding || (sm.autoclickerHoldingP1 && sm.autoclickerP1)) != p1maintain) {
            bgl->queueButton(
                static_cast<int>(PlayerButton::Jump), !bgl->m_player1->m_holdingButtons[1],
                GameManager::sharedState()->getGameVariable(GameVar::Flip2PlayerControls), 0.0
            );
            sm.autoclickerTimerP1 = INT32_MAX;
        }

        if((p2holding || (sm.autoclickerHoldingP2 && sm.autoclickerP2)) != p2maintain &&
            bgl->m_gameState.m_isDualMode && bgl->m_levelSettings->m_twoPlayerMode) {
            bgl->queueButton(
                static_cast<int>(PlayerButton::Jump), !bgl->m_player2->m_holdingButtons[1],
                !GameManager::sharedState()->getGameVariable(GameVar::Flip2PlayerControls), 0.0
            );
            sm.autoclickerTimerP2 = INT32_MAX;
        }
    }
}

class $modify(ScarletGJBaseGameLayer, GJBaseGameLayer) {
    void playExitDualEffect(PlayerObject* player) {
        auto& sm = StateManager::get();
        if(!(m_playerDied && sm.noDeathEffect || sm.noEffect))
            GJBaseGameLayer::playExitDualEffect(player);
    }

    void processQueuedButtons(float dt, bool clearInputQueue) {
        runMaintainGravity();
        bool didReleaseGravityOrb = false;
        auto copy                 = m_queuedButtons;

        for(auto button : copy) {
            auto player = button.m_isPlayer2 ^ GameManager::sharedState()->getGameVariable(
                              GameVar::Flip2PlayerControls
                          )
                              ? m_player2
                              : m_player1;

            if(sm.autoSwift || sm.releaseGravityOrbsPrevent) {
                m_queuedButtons.erase(
                    std::remove_if(
                        m_queuedButtons.begin(), m_queuedButtons.end(),
                        [](auto input) { return !input.m_isPush; }
                    ),
                    m_queuedButtons.end()
                );
                sm.releaseGravityOrbsPrevent = false;
            }

            if(button.m_isPush) {
                PlayerButtonCommand fakeInput;
                fakeInput.m_isPlayer2 = button.m_isPlayer2;
                fakeInput.m_button    = PlayerButton::Jump;
                fakeInput.m_step      = 0;
                fakeInput.m_timestamp = 0.0;
                auto index            = player->m_touchingRings->count();

                for(auto i = 0; i < index; i++) {
                    auto orb = static_cast<RingObject*>(player->m_touchingRings->objectAtIndex(i));
                    if(orb->m_objectType == GameObjectType::DashRing && sm.clickGreenDash) {
                        fakeInput.m_isPush = false;
#ifndef GEODE_IS_ANDROID
                        m_queuedButtons.insert(m_queuedButtons.begin(), fakeInput);
#else
                        m_queuedButtons.push_back(fakeInput);
                        for(size_t i = m_queuedButtons.size() - 1; i > 0; --i) // workaround for geode bug
                            std::swap(m_queuedButtons[i], m_queuedButtons[i - 1]);
#endif

                        fakeInput.m_isPush = true;
#ifndef GEODE_IS_ANDROID
                        m_queuedButtons.insert(m_queuedButtons.begin(), fakeInput);
#else
                        m_queuedButtons.push_back(fakeInput);
                        for(size_t i = m_queuedButtons.size() - 1; i > 0; --i) // workaround for geode bug
                            std::swap(m_queuedButtons[i], m_queuedButtons[i - 1]);
#endif
                    } else break;
                }

                for(auto i = 0; i < index; i++) {
                    auto orb = static_cast<RingObject*>(player->m_touchingRings->objectAtIndex(i));
                    if(orb->m_objectType == GameObjectType::DropRing && (
                        sm.blackOrbUfo || sm.straightUfo || sm.clickBlackOrbs)) {
                        if((player->m_yVelocity <= 0 && !player->m_isUpsideDown) ||
                            (player->m_yVelocity >= 0 && player->m_isUpsideDown) ||
                            sm.clickBlackOrbs) {
                            fakeInput.m_isPush = false;
#ifndef GEODE_IS_ANDROID
                            m_queuedButtons.insert(m_queuedButtons.begin(), fakeInput);
#else
                            m_queuedButtons.push_back(fakeInput);
                            for(size_t i = m_queuedButtons.size() - 1; i > 0; --i) // workaround for geode bug
                                std::swap(m_queuedButtons[i], m_queuedButtons[i - 1]);
#endif

                            fakeInput.m_isPush = true;
#ifndef GEODE_IS_ANDROID
                            m_queuedButtons.insert(m_queuedButtons.begin(), fakeInput);
#else
                            m_queuedButtons.push_back(fakeInput);
                            for(size_t i = m_queuedButtons.size() - 1; i > 0; --i) // workaround for geode bug
                                std::swap(m_queuedButtons[i], m_queuedButtons[i - 1]);
#endif
                        }
                    } else break;
                }

                for(auto i = 0; i < index; i++) {
                    auto orb = static_cast<RingObject*>(player->m_touchingRings->objectAtIndex(i));
                    if((orb->m_objectType == GameObjectType::GravityDashRing ||
                            orb->m_objectType == GameObjectType::GravityRing ||
                            orb->m_objectType == GameObjectType::GreenRing) &&
                        sm.maintainGravity && !didReleaseGravityOrb) {
                        fakeInput.m_isPush = false;
                        m_queuedButtons.push_back(fakeInput);
                        didReleaseGravityOrb         = true;
                        sm.releaseGravityOrbsPrevent = true;
                    }
                }

                if(sm.extraClick) {
                    for(int i = 0; i < sm.extraClickAmount; i++) {
                        fakeInput.m_isPush = false;
#ifndef GEODE_IS_ANDROID
                        m_queuedButtons.insert(m_queuedButtons.begin(), fakeInput);
#else
                        m_queuedButtons.push_back(fakeInput);
                        for(size_t i = m_queuedButtons.size() - 1; i > 0; --i) // workaround for geode bug
                            std::swap(m_queuedButtons[i], m_queuedButtons[i - 1]);
#endif

                        fakeInput.m_isPush = true;
#ifndef GEODE_IS_ANDROID
                        m_queuedButtons.insert(m_queuedButtons.begin(), fakeInput);
#else
                        m_queuedButtons.push_back(fakeInput);
                        for(size_t i = m_queuedButtons.size() - 1; i > 0; --i) // workaround for geode bug
                            std::swap(m_queuedButtons[i], m_queuedButtons[i - 1]);
#endif
                    }
                }

                if(sm.autoSwift && m_queuedButtons.back().m_isPush) {
                    fakeInput.m_isPush = false;
                    m_queuedButtons.push_back(fakeInput);
                }
            }
        }
        GJBaseGameLayer::processQueuedButtons(dt, clearInputQueue);
    }

    static void onModify(auto& self) {
        if(!self.setHookPriorityPre("GJBaseGameLayer::processQueuedButtons", Priority::First)) {
            geode::log::warn("Failed to set hook priority.");
        }
    }

    void updateColor(
        ccColor3B& color, float fadeTime, int colorID, bool blending, float opacity,
        ccHSVValue& copyHSV, int colorIDToCopy, bool copyOpacity,
        EffectGameObject* callerObject, int unk1, int unk2
    ) {
        if(!PlayLayer::get() || !sm.layoutMode)
            return GJBaseGameLayer::updateColor(
                color, fadeTime, colorID, blending, opacity, copyHSV,
                colorIDToCopy, copyOpacity, callerObject, unk1, unk2
            );

        switch(colorID) {
            case 1000: { // BG
                color = sm.layoutModeColorBackground;
                break;
            }
            case 1001: { // G1
                color = sm.layoutModeColorGround;
                break;
            }
            default: {
                color = {255, 255, 255};
                break;
            }
        }
        GJBaseGameLayer::updateColor(
            color, fadeTime, colorID, blending, opacity, copyHSV,
            colorIDToCopy, copyOpacity, callerObject, unk1, unk2
        );
    }

    void createBackground(int background) {
        if(sm.layoutMode && !LevelEditorLayer::get())
            background = 13;
        GJBaseGameLayer::createBackground(background);
    }

    void createMiddleground(int middleground) {
        if(sm.layoutMode && !LevelEditorLayer::get())
            middleground = 0;
        GJBaseGameLayer::createMiddleground(middleground);
    }
};

$execute {
    ScarletUtils::UpdateHook::preTps(
        [](bool isHalfTick) {
            auto bgl = GJBaseGameLayer::get();

            if(sm.layoutMode)
                bgl->toggleGlitter(false);
            sm.clickedJumpPad       = false;
            sm.optimizeRingJump     = false;
            sm.optimizeStartDashing = false;
            sm.optimizeStopDashing  = false;

            if(sm.straightUfo) {
                if(sm.straightUfoP1 &&
                    ((bgl->m_player1->getPositionY() < sm.straightUfoTargetP1 - sm.straightUfoThresholdP1 &&
                            bgl->m_player1->m_yVelocity <= 0 && !bgl->m_player1->m_isUpsideDown) ||
                        (bgl->m_player1->getPositionY() > sm.straightUfoTargetP1 + sm.straightUfoThresholdP1 &&
                            bgl->m_player1->m_yVelocity > 0 && !bgl->m_player1->m_isUpsideDown) ||
                        (bgl->m_player1->getPositionY() > sm.straightUfoTargetP1 + sm.straightUfoThresholdP1 &&
                            bgl->m_player1->m_yVelocity >= 0 && bgl->m_player1->m_isUpsideDown) ||
                        (bgl->m_player1->getPositionY() < sm.straightUfoTargetP1 - sm.straightUfoThresholdP1 &&
                            bgl->m_player1->m_yVelocity < 0 && bgl->m_player1->m_isUpsideDown))) {
                    bgl->queueButton(
                        static_cast<int>(PlayerButton::Jump), false,
                        GameManager::sharedState()->getGameVariable(GameVar::Flip2PlayerControls), 0.0
                    );
                    bgl->queueButton(
                        static_cast<int>(PlayerButton::Jump), true,
                        GameManager::sharedState()->getGameVariable(GameVar::Flip2PlayerControls), 0.0
                    );
                }

                if(sm.straightUfoP2 &&
                    ((bgl->m_player2->getPositionY() < sm.straightUfoTargetP2 - sm.straightUfoThresholdP2 &&
                            bgl->m_player2->m_yVelocity <= 0 && !bgl->m_player2->m_isUpsideDown) ||
                        (bgl->m_player2->getPositionY() > sm.straightUfoTargetP2 + sm.straightUfoThresholdP2 &&
                            bgl->m_player2->m_yVelocity > 0 && !bgl->m_player2->m_isUpsideDown) ||
                        (bgl->m_player2->getPositionY() > sm.straightUfoTargetP2 + sm.straightUfoThresholdP2 &&
                            bgl->m_player2->m_yVelocity >= 0 && bgl->m_player2->m_isUpsideDown) ||
                        (bgl->m_player2->getPositionY() < sm.straightUfoTargetP2 - sm.straightUfoThresholdP2 &&
                            bgl->m_player2->m_yVelocity < 0 && bgl->m_player2->m_isUpsideDown))) {
                    bgl->queueButton(
                        static_cast<int>(PlayerButton::Jump), false,
                        !GameManager::sharedState()->getGameVariable(GameVar::Flip2PlayerControls), 0.0
                    );
                    bgl->queueButton(
                        static_cast<int>(PlayerButton::Jump), true,
                        !GameManager::sharedState()->getGameVariable(GameVar::Flip2PlayerControls), 0.0
                    );
                }
            }

            if(sm.straightFly) {
                if(sm.straightFlyP1 &&
                    ((bgl->m_player1->getYVelocity() < -sm.straightFlyThresholdP1 &&
                            !bgl->m_player1->m_holdingButtons[1] && !bgl->m_player1->m_isUpsideDown) ||
                        (bgl->m_player1->getYVelocity() > sm.straightFlyThresholdP1 &&
                            bgl->m_player1->m_holdingButtons[1] && !bgl->m_player1->m_isUpsideDown) ||
                        (bgl->m_player1->getYVelocity() > sm.straightFlyThresholdP1 &&
                            !bgl->m_player1->m_holdingButtons[1] && bgl->m_player1->m_isUpsideDown) ||
                        (bgl->m_player1->getYVelocity() < -sm.straightFlyThresholdP1 &&
                            bgl->m_player1->m_holdingButtons[1] && bgl->m_player1->m_isUpsideDown)))
                    bgl->queueButton(
                        static_cast<int>(PlayerButton::Jump), !bgl->m_player1->m_holdingButtons[1],
                        GameManager::sharedState()->getGameVariable(GameVar::Flip2PlayerControls), 0.0
                    );

                if(sm.straightFlyP2 &&
                    ((bgl->m_player2->getYVelocity() < -sm.straightFlyThresholdP2 &&
                            !bgl->m_player2->m_holdingButtons[1] && !bgl->m_player2->m_isUpsideDown) ||
                        (bgl->m_player2->getYVelocity() > sm.straightFlyThresholdP2 &&
                            bgl->m_player2->m_holdingButtons[1] && !bgl->m_player2->m_isUpsideDown) ||
                        (bgl->m_player2->getYVelocity() > sm.straightFlyThresholdP2 &&
                            !bgl->m_player2->m_holdingButtons[1] && bgl->m_player2->m_isUpsideDown) ||
                        (bgl->m_player2->getYVelocity() < -sm.straightFlyThresholdP2 &&
                            bgl->m_player2->m_holdingButtons[1] && bgl->m_player2->m_isUpsideDown)))
                    bgl->queueButton(
                        static_cast<int>(PlayerButton::Jump), !bgl->m_player2->m_holdingButtons[1],
                        !GameManager::sharedState()->getGameVariable(GameVar::Flip2PlayerControls), 0.0
                    );
            }

            if(sm.autoclickerP1) {
                if(sm.autoclickerHoldingP1 && sm.autoclickerTimerP1 >= sm.autoclickerHoldP1) {
                    if(!sm.autoclickerSwiftP1)
                        bgl->queueButton(
                            static_cast<int>(PlayerButton::Jump), false,
                            GameManager::sharedState()->getGameVariable(GameVar::Flip2PlayerControls), 0.0
                        );
                    else {
                        bgl->queueButton(
                            static_cast<int>(PlayerButton::Jump), true,
                            GameManager::sharedState()->getGameVariable(GameVar::Flip2PlayerControls), 0.0
                        );
                        bgl->queueButton(
                            static_cast<int>(PlayerButton::Jump), false,
                            GameManager::sharedState()->getGameVariable(GameVar::Flip2PlayerControls), 0.0
                        );
                    }
                    sm.autoclickerHoldingP1 = false;
                    sm.autoclickerTimerP1   = 0;
                }
                if(!sm.autoclickerHoldingP1 && sm.autoclickerTimerP1 >= sm.autoclickerEveryP1) {
                    if(!sm.autoclickerSwiftP1)
                        bgl->queueButton(
                            static_cast<int>(PlayerButton::Jump), true,
                            GameManager::sharedState()->getGameVariable(GameVar::Flip2PlayerControls), 0.0
                        );
                    else {
                        bgl->queueButton(
                            static_cast<int>(PlayerButton::Jump), true,
                            GameManager::sharedState()->getGameVariable(GameVar::Flip2PlayerControls), 0.0
                        );
                        bgl->queueButton(
                            static_cast<int>(PlayerButton::Jump), false,
                            GameManager::sharedState()->getGameVariable(GameVar::Flip2PlayerControls), 0.0
                        );
                    }
                    sm.autoclickerHoldingP1 = true;
                    sm.autoclickerTimerP1   = 0;
                }
                sm.autoclickerTimerP1++;
            }
            if(sm.autoclickerP2) {
                if(sm.autoclickerHoldingP2 && sm.autoclickerTimerP2 >= sm.autoclickerHoldP2) {
                    if(!sm.autoclickerSwiftP2)
                        bgl->queueButton(
                            static_cast<int>(PlayerButton::Jump), false,
                            !GameManager::sharedState()->getGameVariable(GameVar::Flip2PlayerControls), 0.0
                        );
                    else {
                        bgl->queueButton(
                            static_cast<int>(PlayerButton::Jump), true,
                            !GameManager::sharedState()->getGameVariable(GameVar::Flip2PlayerControls), 0.0
                        );
                        bgl->queueButton(
                            static_cast<int>(PlayerButton::Jump), false,
                            !GameManager::sharedState()->getGameVariable(GameVar::Flip2PlayerControls), 0.0
                        );
                    }
                    sm.autoclickerHoldingP2 = false;
                    sm.autoclickerTimerP2   = 0;
                }
                if(!sm.autoclickerHoldingP2 && sm.autoclickerTimerP2 >= sm.autoclickerEveryP2) {
                    if(!sm.autoclickerSwiftP2)
                        bgl->queueButton(
                            static_cast<int>(PlayerButton::Jump), true,
                            !GameManager::sharedState()->getGameVariable(GameVar::Flip2PlayerControls), 0.0
                        );
                    else {
                        bgl->queueButton(
                            static_cast<int>(PlayerButton::Jump), true,
                            !GameManager::sharedState()->getGameVariable(GameVar::Flip2PlayerControls), 0.0
                        );
                        bgl->queueButton(
                            static_cast<int>(PlayerButton::Jump), false,
                            !GameManager::sharedState()->getGameVariable(GameVar::Flip2PlayerControls), 0.0
                        );
                    }
                    sm.autoclickerHoldingP2 = true;
                    sm.autoclickerTimerP2   = 0;
                }
                sm.autoclickerTimerP2++;
            }

            runMaintainGravity();
        }
    );
};
