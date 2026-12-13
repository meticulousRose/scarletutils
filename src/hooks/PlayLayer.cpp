#include <Geode/modify/PlayLayer.hpp>
#include "../includes.hpp"

import Utils;
import StateManager;
static auto& sm = StateManager::get();

static constexpr std::bitset<3613> filter = []() {
    std::bitset<3613> set;
    for(int x : {
            2015, 15, 16, 17, 221, 743, 744, 899, 900, 915, 1006, 32, 33, 29, 30, 104, 105, 717, 718, 1007, 1520, 2903,
            3029, 3030, 3031, 2999, 3606, 3612, 3009, 3010, 3014, 3015, 3021, 3020, 1818, 1819, 1612, 1613, 3608
        })
        set.set(x);
    return set;
}();

class $modify(ScarletPlayLayer, PlayLayer) {
    struct Fields {
        cocos2d::CCLayerColor* m_startFadeLayer = nullptr;
        cocos2d::CCLayerColor* m_endFadeLayer   = nullptr;
    };

    void addObject(GameObject* object) {
        if(!PlayLayer::get())
            return PlayLayer::addObject(object);

        if(sm.noEffect && object->m_objectType != GameObjectType::InverseMirrorPortal && object->m_objectType !=
            GameObjectType::NormalMirrorPortal)
            object->m_hasNoEffects = true;

        if(!sm.layoutMode)
            return PlayLayer::addObject(object);

        if(bitsetContains(filter, object->m_objectID)) {
            object->m_isHide = true;
            return;
        }

        object->m_hasNoGlow           = true;
        object->m_isHide              = false;
        object->m_hasNoAudioScale     = false;
        object->m_detailUsesHSV       = false;
        object->m_baseUsesHSV         = false;
        object->m_activeDetailColorID = -1;
        object->m_activeMainColorID   = -1;
        object->m_isDontEnter         = true;
        object->m_isDontFade          = true;
        object->m_ignoreFade          = true;
        object->m_ignoreEnter         = true;
        object->m_hasParticles        = false;
        object->setOpacity(255);
        if(!sm.noEffect)
            object->m_hasNoEffects = false;

        PlayLayer::addObject(object);
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        auto& sm = StateManager::get();

        if(player->m_isDead || object == m_anticheatSpike)
            return PlayLayer::destroyPlayer(player, object);

        if(sm.noclip && sm.noclipP1 && player == m_player1) return;
        if(sm.noclip && sm.noclipP2 && player == m_player2) return;

        PlayLayer::destroyPlayer(player, object);

        sm.flipPlayer = player->m_isSecondPlayer ? 2 : 1;

        sm.autoclickerHoldingP1 = false;
        sm.autoclickerTimerP1   = INT_MAX;
        sm.autoclickerHoldingP2 = false;
        sm.autoclickerTimerP2   = INT_MAX;
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        if(sm.flipOnDeath && sm.flipPlayer != 0) {
            if(sm.flipOnDeathP1 && sm.flipPlayer == 1 || sm.flipOnDeathBoth) {
                if(!sm.flipOnDeathSwift) {
                    if(sm.flipOnDeathLogicP1) {
                        queueButton(
                            static_cast<int>(PlayerButton::Jump), true, false ^
                            GameManager::sharedState()->getGameVariable(
                                GameVar::Flip2PlayerControls
                            ), 0.0
                        );
                    }
                    sm.flipPlayer         = 0;
                    sm.flipOnDeathLogicP1 = !sm.flipOnDeathLogicP1;
                } else {
                    queueButton(
                        static_cast<int>(PlayerButton::Jump), true, false ^
                        GameManager::sharedState()->getGameVariable(
                            GameVar::Flip2PlayerControls
                        ), 0.0
                    );
                    queueButton(
                        static_cast<int>(PlayerButton::Jump), false, false ^
                        GameManager::sharedState()->getGameVariable(
                            GameVar::Flip2PlayerControls
                        ), 0.0
                    );
                    sm.flipPlayer = 0;
                }
            }
            if(sm.flipOnDeathP2 && sm.flipPlayer == 2 || sm.flipOnDeathBoth) {
                if(!sm.flipOnDeathSwift) {
                    if(sm.flipOnDeathLogicP2 || sm.flipOnDeathSwift) {
                        queueButton(
                            static_cast<int>(PlayerButton::Jump), true, true ^
                            GameManager::sharedState()->getGameVariable(
                                GameVar::Flip2PlayerControls
                            ), 0.0
                        );
                    }
                    sm.flipPlayer         = 0;
                    sm.flipOnDeathLogicP2 = !sm.flipOnDeathLogicP2;
                } else {
                    queueButton(
                        static_cast<int>(PlayerButton::Jump), true, true ^
                        GameManager::sharedState()->getGameVariable(
                            GameVar::Flip2PlayerControls
                        ), 0.0
                    );
                    queueButton(
                        static_cast<int>(PlayerButton::Jump), false, true ^
                        GameManager::sharedState()->getGameVariable(
                            GameVar::Flip2PlayerControls
                        ), 0.0
                    );
                    sm.flipPlayer = 0;
                }
            }
            this->processQueuedButtons(0, true);
#ifdef GEODE_IS_WINDOWS
            if(sm.flipOnDeathUnfreeze)
                PostMessage(sm.hwnd, WM_KEYDOWN, 0x56, 0);
            PostMessage(sm.hwnd, WM_KEYUP, 0x56, 0);
#endif
        }
    }

    static void onModify(auto& self) {
        if(!self.setHookPriorityPre("PlayLayer::resetLevel", Priority::First)) {
            geode::log::warn("Failed to set hook priority.");
        }
    }

    void applyStartFade() {
        auto m_startFadeLayer = m_fields->m_startFadeLayer;

        if(sm.fadeLevel && sm.fadeLevelInDuration > 0) {
            if(m_startFadeLayer) return;

            auto winSize     = CCDirector::sharedDirector()->getWinSize();
            m_startFadeLayer = CCLayerColor::create(ccc4(0, 0, 0, 255), winSize.width, winSize.height);

            this->addChild(m_startFadeLayer, 100);

            auto fadeAction   = CCFadeOut::create(sm.fadeLevelInDuration);
            auto removeAction = CCRemoveSelf::create();
            m_startFadeLayer->runAction(CCSequence::create(fadeAction, removeAction, nullptr));

            if(sm.fadeAudio && sm.fadeAudioInDuration > 0) {
                FMODAudioEngine::sharedEngine()->fadeMusic(sm.fadeAudioInDuration, 0, 0.0f, 1.f);
            }
        }
    }

    void onEnterTransitionDidFinish() {
        if(sm.layoutMode) GJBaseGameLayer::get()->toggleGlitter(false);

        PlayLayer::onEnterTransitionDidFinish();
    }

    void startGame() {
        PlayLayer::startGame();
        this->applyStartFade();

        if(sm.restartFirstFrame) {
            geode::queueInMainThread([this] { PlayLayer::get()->resetLevel(); });
        }
    }

    void showEndLayer() {
        PlayLayer::showEndLayer();

        auto m_endFadeLayer = m_fields->m_endFadeLayer;
        if(sm.fadeLevel && sm.fadeLevelOutDuration > 0) {
            if(m_endFadeLayer)
                return;

            auto winSize   = CCDirector::sharedDirector()->getWinSize();
            m_endFadeLayer = CCLayerColor::create(ccc4(0, 0, 0, 255), winSize.width, winSize.height);

            this->addChild(m_endFadeLayer, 1000);

            auto fadeIn = CCFadeIn::create(sm.fadeLevelOutDuration);

            m_endFadeLayer->runAction(fadeIn);

            if(sm.fadeAudio && sm.fadeAudioOutDuration > 0) {
                FMODAudioEngine::sharedEngine()->fadeMusic(sm.fadeAudioOutDuration, 0, 1.0f, 0.0f);
            }
        }
    }

    void showNewBest(bool newReward, int orbs, int diamonds, bool demonKey, bool noRetry, bool noTitle) {
        if(!sm.hideNewBest)
            PlayLayer::showNewBest(newReward, orbs, diamonds, demonKey, noRetry, noTitle);
    }

    void playGravityEffect(bool flip) {
        if(!sm.noEffect)
            PlayLayer::playGravityEffect(flip);
    }
};
