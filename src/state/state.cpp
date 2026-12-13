module;

#include "../includes.hpp"

module StateManager;

void StateManager::initialize() {
#ifdef GEODE_IS_WINDOWS
    HWND hwnd = FindWindow(nullptr, "Geometry Dash");
#endif

    noDeathEffect = Mod::get()->getSavedValue<bool>("noDeathEffect", false);
    hideEndscreen = Mod::get()->getSavedValue<bool>("hideEndscreen", false);
    hideNewBest   = Mod::get()->getSavedValue<bool>("hideNewBest", false);
    noEffect      = Mod::get()->getSavedValue<bool>("noEffect", false);

    fadeLevel            = Mod::get()->getSavedValue<bool>("fadeLevel", false);
    fadeLevelInDuration  = Mod::get()->getSavedValue<double>("fadeLevelInDuration", 0.5);
    fadeLevelOutDuration = Mod::get()->getSavedValue<double>("fadeLevelOutDuration", 1.0);

    fadeAudio            = Mod::get()->getSavedValue<bool>("fadeAudio", false);
    fadeAudioInDuration  = Mod::get()->getSavedValue<double>("fadeAudioInDuration", 0.5);
    fadeAudioOutDuration = Mod::get()->getSavedValue<double>("fadeAudioOutDuration", 1.0);

    straightFlyP1          = Mod::get()->getSavedValue<bool>("straightFlyP1", false);
    straightFlyP2          = Mod::get()->getSavedValue<bool>("straightFlyP2", false);
    straightFlyThresholdP1 = Mod::get()->getSavedValue<double>("straightFlyThresholdP1", 0.0);
    straightFlyThresholdP2 = Mod::get()->getSavedValue<double>("straightFlyThresholdP2", 0.0);

    straightUfoP1          = Mod::get()->getSavedValue<bool>("straightUfoP1", false);
    straightUfoP2          = Mod::get()->getSavedValue<bool>("straightUfoP2", false);
    straightUfoTargetP1    = Mod::get()->getSavedValue<double>("straightUfoTargetP1", 135.0);
    straightUfoTargetP2    = Mod::get()->getSavedValue<double>("straightUfoTargetP2", 135.0);
    straightUfoThresholdP1 = Mod::get()->getSavedValue<double>("straightUfoThresholdP1", 0.0);
    straightUfoThresholdP2 = Mod::get()->getSavedValue<double>("straightUfoThresholdP2", 0.0);

    layoutModeColorBackground =
        Mod::get()->getSavedValue<cocos2d::ccColor3B>("layoutModeColorBackground", {160, 160, 160});
    layoutModeColorGround =
        Mod::get()->getSavedValue<cocos2d::ccColor3B>("layoutModeColorGround", {160, 160, 160});

    flipOnDeath         = false;
    flipOnDeathBoth     = false;
    flipOnDeathP1       = true;
    flipOnDeathP2       = true;
    flipOnDeathLogicP2  = true;
    flipOnDeathLogicP1  = true;
    flipOnDeathSwift    = false;
    flipOnDeathUnfreeze = false;

    autoUnfreeze     = false;
    autoSwift        = false;
    extraClick       = false;
    extraClickAmount = 1;

    clickGreenDash   = false;
    clickBlackOrbs   = false;
    clickJumpPads    = false;
    clickGravityPads = false;
    clickedJumpPad   = false;

    straightFly = false;
    straightUfo = false;

    maintainGravity = false;

    autoclickerP1 = false;
    autoclickerP2 = false;

    autoclickerEveryP1 = 1;
    autoclickerEveryP2 = 1;
    autoclickerHoldP1  = 1;
    autoclickerHoldP2  = 1;

    autoclickerTimerP1   = 0;
    autoclickerTimerP2   = 0;
    autoclickerHoldingP1 = false;
    autoclickerHoldingP2 = false;

    autoclickerSwiftP1 = false;
    autoclickerSwiftP2 = false;

    noclip   = false;
    noclipP1 = true;
    noclipP2 = true;

    spamCheckpoints   = false;
    restartFirstFrame = false;

    layoutMode  = false;
    blackOrbUfo = false;

    releaseGravityOrbsPrevent = false;
    optimizeStackedOrbs       = Mod::get()->getSavedValue<bool>("optimizeStackedOrbs", false);

    optimizeRingJump     = false;
    optimizeStartDashing = false;
    optimizeStopDashing  = false;
}
