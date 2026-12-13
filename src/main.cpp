#include <imgui-cocos.hpp>
#include "includes.hpp"

import GUI;

$on_mod (Loaded) {
    listenForKeybindSettingPresses(
        "scarlet.utils/menu",
        [](Keybind const& keybind, bool down, bool repeat, double timestamp) {
            if(down && !repeat)
                ImGuiCocos::get().toggle();
        }
    );

#ifdef GEODE_IS_DESKTOP
    float fontSize = 21.f;
#else
    float fontSize = 36.f;
#endif

    ImGuiCocos::get()
       .setup(
            [] {
                ScarletUtilsGUI::setup();
            }
        ).draw(
            [] {
                ScarletUtilsGUI::draw();
            }
        ).setVisible(false); // hide on launch
}
