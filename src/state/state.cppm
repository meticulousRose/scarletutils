module;

#include "../includes.hpp"

export module StateManager;

export struct StateManager {
#ifdef GEODE_IS_WINDOWS
    HWND hwnd;
#endif
    bool noDeathEffect;
    bool hideEndscreen;
    bool hideNewBest;
    bool noEffect;

    bool fadeLevel;
    double fadeLevelInDuration;
    double fadeLevelOutDuration;

    bool fadeAudio;
    double fadeAudioInDuration;
    double fadeAudioOutDuration;

    bool straightFlyP1;
    bool straightFlyP2;
    double straightFlyThresholdP1;
    double straightFlyThresholdP2;

    bool straightUfoP1;
    bool straightUfoP2;
    double straightUfoTargetP1;
    double straightUfoTargetP2;
    double straightUfoThresholdP1;
    double straightUfoThresholdP2;

    cocos2d::ccColor3B layoutModeColorBackground;
    cocos2d::ccColor3B layoutModeColorGround;

    int flipPlayer;
    bool flipOnDeath;
    bool flipOnDeathBoth;
    bool flipOnDeathP1;
    bool flipOnDeathP2;
    bool flipOnDeathLogicP1;
    bool flipOnDeathLogicP2;
    bool flipOnDeathSwift;
    bool flipOnDeathUnfreeze;

    bool autoUnfreeze;
    bool autoSwift;
    bool extraClick;
    int extraClickAmount;

    bool clickGreenDash;
    bool clickBlackOrbs;
    bool clickJumpPads;
    bool clickGravityPads;
    bool clickedJumpPad;

    bool straightFly;
    bool straightUfo;

    bool maintainGravity;

    bool autoclickerP1;
    bool autoclickerP2;

    int autoclickerEveryP1;
    int autoclickerEveryP2;
    int autoclickerHoldP1;
    int autoclickerHoldP2;

    int autoclickerTimerP1;
    int autoclickerTimerP2;
    bool autoclickerHoldingP1;
    bool autoclickerHoldingP2;

    bool autoclickerSwiftP1;
    bool autoclickerSwiftP2;

    bool noclip;
    bool noclipP1;
    bool noclipP2;

    bool spamCheckpoints;
    bool restartFirstFrame;

    bool layoutMode;
    bool blackOrbUfo;

    bool releaseGravityOrbsPrevent;
    bool optimizeStackedOrbs;

    // not settings
    bool optimizeRingJump;
    bool optimizeStartDashing;
    bool optimizeStopDashing;

    void initialize();

    static StateManager& get() {
        static StateManager i;
        return i;
    }

private:
    StateManager()  = default;
    ~StateManager() = default;
};