module;

#include <Geode/utils/function.hpp>

export module Updater;

export namespace ScarletUtils::UpdateHook {
    void preTps(geode::Function<void(bool)> func);
    void latePostTps(geode::Function<void(bool)> func);
    void postTps(geode::Function<void(bool)> func);
}
