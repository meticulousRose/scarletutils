#include <imgui-cocos.hpp>
#include "includes.hpp"

import GUI;

$on_mod(Loaded) {
    listenForKeybindSettingPresses(
        "scarlet.utils/menu",
        [](const Keybind& keybind, bool down, bool repeat, double timestamp) {
            if(down && !repeat)
                ImGuiCocos::get().toggle();
        }
    );

    ImGuiCocos::get()
       .setup(
            [] { ScarletUtilsGUI::setup(); }
        ).draw(
            [] { ScarletUtilsGUI::draw(); }
        ).setVisible(false); // hide on launch
}
