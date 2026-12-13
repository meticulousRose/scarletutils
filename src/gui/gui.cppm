module;

#include <imgui.h>
#include "../includes.hpp"

export module GUI;

import Utils;
import StateManager;

export struct ScarletUtilsGUI {
    static void setup();
    static void draw();
};

module :private;

void ScarletUtilsGUI::setup() {
#ifdef GEODE_IS_DESKTOP
    constexpr float fontSize = 21.f;
#else
    constexpr float fontSize = 36.f;
#endif

    auto* font = ImGui::GetIO().Fonts->AddFontFromFileTTF(
        (Mod::get()->getResourcesDir() / "font.ttf").string().c_str(),
        fontSize
    );
    ImGui::GetIO().FontDefault = font;

    ImGuiStyle& style = ImGui::GetStyle();

    style.Alpha                    = 1.0f;
    style.DisabledAlpha            = 0.4f;
    style.WindowPadding            = ImVec2(8.0f, 8.0f);
    style.WindowRounding           = 4.0f;
    style.WindowBorderSize         = 0.0f;
    style.WindowMinSize            = ImVec2(32.0f, 32.0f);
    style.WindowTitleAlign         = ImVec2(0.5f, 0.5f);
    style.WindowMenuButtonPosition = ImGuiDir_None;
    style.ChildRounding            = 4.0f;
    style.ChildBorderSize          = 1.0f;
    style.PopupRounding            = 4.0f;
    style.PopupBorderSize          = 1.0f;
    style.FramePadding             = ImVec2(5.0f, 2.0f);
    style.FrameRounding            = 3.0f;
    style.FrameBorderSize          = 1.0f;
    style.ItemSpacing              = ImVec2(6.0f, 6.0f);
    style.ItemInnerSpacing         = ImVec2(6.0f, 6.0f);
    style.CellPadding              = ImVec2(6.0f, 6.0f);
    style.IndentSpacing            = 25.0f;
    style.ColumnsMinSpacing        = 6.0f;
    style.ScrollbarSize            = 15.0f;
    style.ScrollbarRounding        = 9.0f;
    style.GrabMinSize              = 10.0f;
    style.GrabRounding             = 3.0f;
    style.TabRounding              = 4.0f;
    style.TabBorderSize            = 1.0f;
    style.ColorButtonPosition      = ImGuiDir_Right;
    style.ButtonTextAlign          = ImVec2(0.5f, 0.5f);
    style.SelectableTextAlign      = ImVec2(0.0f, 0.0f);

    style.Colors[ImGuiCol_Text]                  = ImVec4(0.8583691f, 0.8583605f, 0.8583605f, 1.0f);
    style.Colors[ImGuiCol_TextDisabled]          = ImVec4(0.49803922f, 0.49803922f, 0.49803922f, 1.0f);
    style.Colors[ImGuiCol_WindowBg]              = ImVec4(0.09803922f, 0.09803922f, 0.09803922f, 1.0f);
    style.Colors[ImGuiCol_ChildBg]               = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
    style.Colors[ImGuiCol_PopupBg]               = ImVec4(0.09803922f, 0.09803922f, 0.09803922f, 1.0f);
    style.Colors[ImGuiCol_Border]                = ImVec4(0.1882353f, 0.1882353f, 0.1882353f, 0.5f);
    style.Colors[ImGuiCol_BorderShadow]          = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
    style.Colors[ImGuiCol_FrameBg]               = ImVec4(0.047058824f, 0.047058824f, 0.047058824f, 0.54f);
    style.Colors[ImGuiCol_FrameBgHovered]        = ImVec4(0.1882353f, 0.1882353f, 0.1882353f, 0.54f);
    style.Colors[ImGuiCol_FrameBgActive]         = ImVec4(0.2f, 0.21960784f, 0.22745098f, 1.0f);
    style.Colors[ImGuiCol_TitleBg]               = ImVec4(0.0f, 0.0f, 0.0f, 1.0f);
    style.Colors[ImGuiCol_TitleBgActive]         = ImVec4(0.05882353f, 0.05882353f, 0.05882353f, 1.0f);
    style.Colors[ImGuiCol_TitleBgCollapsed]      = ImVec4(0.0f, 0.0f, 0.0f, 1.0f);
    style.Colors[ImGuiCol_MenuBarBg]             = ImVec4(0.13725491f, 0.13725491f, 0.13725491f, 1.0f);
    style.Colors[ImGuiCol_ScrollbarBg]           = ImVec4(0.047058824f, 0.047058824f, 0.047058824f, 0.54f);
    style.Colors[ImGuiCol_ScrollbarGrab]         = ImVec4(0.3372549f, 0.3372549f, 0.3372549f, 0.54f);
    style.Colors[ImGuiCol_ScrollbarGrabHovered]  = ImVec4(0.4f, 0.4f, 0.4f, 0.54f);
    style.Colors[ImGuiCol_ScrollbarGrabActive]   = ImVec4(0.5568628f, 0.5568628f, 0.5568628f, 0.54f);
    style.Colors[ImGuiCol_CheckMark]             = ImVec4(0.7424893f, 0.14658587f, 0.2540021f, 1.0f);
    style.Colors[ImGuiCol_SliderGrab]            = ImVec4(0.3372549f, 0.3372549f, 0.3372549f, 0.54f);
    style.Colors[ImGuiCol_SliderGrabActive]      = ImVec4(0.5568628f, 0.5568628f, 0.5568628f, 0.54f);
    style.Colors[ImGuiCol_Button]                = ImVec4(0.047058824f, 0.047058824f, 0.047058824f, 0.54f);
    style.Colors[ImGuiCol_ButtonHovered]         = ImVec4(0.1882353f, 0.1882353f, 0.1882353f, 0.54f);
    style.Colors[ImGuiCol_ButtonActive]          = ImVec4(0.2f, 0.21960784f, 0.22745098f, 1.0f);
    style.Colors[ImGuiCol_Header]                = ImVec4(0.0f, 0.0f, 0.0f, 0.52f);
    style.Colors[ImGuiCol_HeaderHovered]         = ImVec4(0.0f, 0.0f, 0.0f, 0.36f);
    style.Colors[ImGuiCol_HeaderActive]          = ImVec4(0.2f, 0.21960784f, 0.22745098f, 0.33f);
    style.Colors[ImGuiCol_Separator]             = ImVec4(0.2784314f, 0.2784314f, 0.2784314f, 0.29f);
    style.Colors[ImGuiCol_SeparatorHovered]      = ImVec4(0.4392157f, 0.4392157f, 0.4392157f, 0.29f);
    style.Colors[ImGuiCol_SeparatorActive]       = ImVec4(0.4f, 0.4392157f, 0.46666667f, 1.0f);
    style.Colors[ImGuiCol_ResizeGrip]            = ImVec4(0.2784314f, 0.2784314f, 0.2784314f, 0.29f);
    style.Colors[ImGuiCol_ResizeGripHovered]     = ImVec4(0.4392157f, 0.4392157f, 0.4392157f, 0.29f);
    style.Colors[ImGuiCol_ResizeGripActive]      = ImVec4(0.4f, 0.4392157f, 0.46666667f, 1.0f);
    style.Colors[ImGuiCol_Tab]                   = ImVec4(0.0f, 0.0f, 0.0f, 0.52f);
    style.Colors[ImGuiCol_TabHovered]            = ImVec4(0.13725491f, 0.13725491f, 0.13725491f, 1.0f);
    style.Colors[ImGuiCol_TabActive]             = ImVec4(0.2f, 0.2f, 0.2f, 0.36f);
    style.Colors[ImGuiCol_TabUnfocused]          = ImVec4(0.0f, 0.0f, 0.0f, 0.52f);
    style.Colors[ImGuiCol_TabUnfocusedActive]    = ImVec4(0.13725491f, 0.13725491f, 0.13725491f, 1.0f);
    style.Colors[ImGuiCol_PlotLines]             = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);
    style.Colors[ImGuiCol_PlotLinesHovered]      = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);
    style.Colors[ImGuiCol_PlotHistogram]         = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);
    style.Colors[ImGuiCol_PlotHistogramHovered]  = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);
    style.Colors[ImGuiCol_TableHeaderBg]         = ImVec4(0.0f, 0.0f, 0.0f, 0.52f);
    style.Colors[ImGuiCol_TableBorderStrong]     = ImVec4(0.0f, 0.0f, 0.0f, 0.52f);
    style.Colors[ImGuiCol_TableBorderLight]      = ImVec4(0.2784314f, 0.2784314f, 0.2784314f, 0.29f);
    style.Colors[ImGuiCol_TableRowBg]            = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
    style.Colors[ImGuiCol_TableRowBgAlt]         = ImVec4(1.0f, 1.0f, 1.0f, 0.06f);
    style.Colors[ImGuiCol_TextSelectedBg]        = ImVec4(0.2f, 0.21960784f, 0.22745098f, 1.0f);
    style.Colors[ImGuiCol_DragDropTarget]        = ImVec4(0.32941177f, 0.6666667f, 0.85882354f, 1.0f);
    style.Colors[ImGuiCol_NavHighlight]          = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);
    style.Colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.0f, 0.0f, 0.0f, 0.7f);
    style.Colors[ImGuiCol_NavWindowingDimBg]     = ImVec4(1e-6f, 5.9227466e-7f, 5.9227466e-7f, 0.2f);
    style.Colors[ImGuiCol_ModalWindowDimBg]      = ImVec4(1e-6f, 5.751073e-7f, 5.751073e-7f, 0.35f);
}

void ScarletUtilsGUI::draw() {
    auto& sm = StateManager::get();

    ImGui::Begin(
        "Scarlet Utils", nullptr,
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_AlwaysAutoResize
    );

    if(ImGui::BeginTabBar("main")) {
        if(ImGui::BeginTabItem("Gameplay")) {
            ImGui::Checkbox("Flip Input On Death", &sm.flipOnDeath);
            if(ImGui::IsItemHovered()) {
                ImGui::BeginTooltip();
                ImGui::Text("Requires Silicate; Enable Backwards Stepping and Prevent Death.");
                ImGui::EndTooltip();
            }

            ImGui::SameLine();
            if(ImGui::ArrowButton("3y0", ImGuiDir_Right))
                ImGui::OpenPopup("flipOnDeath options");

            if(ImGui::BeginPopup("flipOnDeath options")) {
                ImGui::Checkbox("Player 1##flipOnDeath", &sm.flipOnDeathP1);
                ImGui::Checkbox("Player 2##flipOnDeath", &sm.flipOnDeathP2);
                ImGui::Checkbox("Click Both##flipOnDeath", &sm.flipOnDeathBoth);
                ImGui::Checkbox("Swift##flipOnDeath", &sm.flipOnDeathSwift);
#ifdef GEODE_IS_WINDOWS
                ImGui::Checkbox("Unfreeze##flipOnDeath", &sm.flipOnDeathUnfreeze);
                if(ImGui::IsItemHovered()) {
                    ImGui::BeginTooltip();
                    ImGui::Text("Requires frame advance toggle keybind to be set to V.");
                    ImGui::EndTooltip();
                }
#endif
                ImGui::EndPopup();
            }

            ImGui::Checkbox("Click Green Dash Orbs", &sm.clickGreenDash);

            ImGui::Checkbox("Click Black Orbs", &sm.clickBlackOrbs);

            ImGui::Checkbox("Easy Black Orb UFO", &sm.blackOrbUfo);
            if(ImGui::IsItemHovered()) {
                ImGui::BeginTooltip();
                ImGui::Text("Won't click black orbs if going up (or down depending on gravity).");
                ImGui::EndTooltip();
            }

            ImGui::Checkbox("Click Jump Pads", &sm.clickJumpPads);
            if(ImGui::IsItemHovered()) {
                ImGui::BeginTooltip();
                ImGui::Text("When you hit pink, yellow or red pads, automatically swift click.");
                ImGui::EndTooltip();
            }

            ImGui::Checkbox("Click Gravity Pads", &sm.clickGravityPads);
            if(ImGui::IsItemHovered()) {
                ImGui::BeginTooltip();
                ImGui::Text("When you hit blue pads, automatically swift click.");
                ImGui::EndTooltip();
            }

            ImGui::Checkbox("Maintain Gravity", &sm.maintainGravity);

            ImGui::Checkbox("Auto Straight Fly", &sm.straightFly);
            if(ImGui::IsItemHovered()) {
                ImGui::BeginTooltip();
                ImGui::Text("Attempts to stabilize your ship.");
                ImGui::Text(
                    "Known to drift under certain circumstances, please don't report this as a bug."
                );
                ImGui::EndTooltip();
            }

            ImGui::SameLine();
            if(ImGui::ArrowButton("34z", ImGuiDir_Right))
                ImGui::OpenPopup("straight fly options");

            if(ImGui::BeginPopup("straight fly options")) {
                ImGui::Checkbox("Player 1##ship", &sm.straightFlyP1);
                if(ImGui::IsItemEdited()) {
                    Mod::get()->setSavedValue<bool>("straightFlyP1", sm.straightFlyP1);
                }

                ImGui::PushItemWidth(100.f);
                ImGui::InputDouble(
                    "Threshold##p1ship", &sm.straightFlyThresholdP1,
                    0.0, 0.0, "%.2f"
                );
                if(ImGui::IsItemEdited()) {
                    sm.straightFlyThresholdP1 = std::max(sm.straightFlyThresholdP1, 0.0);
                    Mod::get()->setSavedValue<double>(
                        "straightFlyThresholdP1",
                        sm.straightFlyThresholdP1
                    );
                }

                ImGui::Checkbox("Player 2##ship", &sm.straightFlyP2);
                if(ImGui::IsItemEdited()) {
                    Mod::get()->setSavedValue<bool>("straightFlyP2", sm.straightFlyP2);
                }

                ImGui::PushItemWidth(100.f);
                ImGui::InputDouble(
                    "Threshold##p2ship", &sm.straightFlyThresholdP2,
                    0.0, 0.0, "%.2f"
                );
                if(ImGui::IsItemEdited()) {
                    sm.straightFlyThresholdP2 = std::max(sm.straightFlyThresholdP2, 0.0);
                    Mod::get()->setSavedValue<double>(
                        "straightFlyThresholdP2",
                        sm.straightFlyThresholdP2
                    );
                }
                ImGui::EndPopup();
            }

            ImGui::Checkbox("Auto Straight Ufo", &sm.straightUfo);
            if(ImGui::IsItemHovered()) {
                ImGui::BeginTooltip();
                ImGui::Text("Stabilizes your UFO on a Y position.");
                ImGui::EndTooltip();
            }

            ImGui::SameLine();
            if(ImGui::ArrowButton("920", ImGuiDir_Right))
                ImGui::OpenPopup("straight ufo options");

            if(ImGui::BeginPopup("straight ufo options")) {
                ImGui::Checkbox("Player 1##ufo", &sm.straightUfoP1);
                if(ImGui::IsItemEdited()) {
                    Mod::get()->setSavedValue<bool>("straightUfoP1", sm.straightUfoP1);
                }

                ImGui::PushItemWidth(100.f);
                ImGui::InputDouble(
                    "Y Position Target##p1ufo",
                    &sm.straightUfoTargetP1, 0.0, 0.0, "%.5f"
                );
                if(ImGui::IsItemEdited()) {
                    sm.straightUfoTargetP1 = std::max(sm.straightUfoTargetP1, 0.0);
                    Mod::get()->setSavedValue<double>(
                        "straightUfoTargetP1",
                        sm.straightUfoTargetP1
                    );
                }

                ImGui::InputDouble(
                    "Threshold##p1ufo", &sm.straightUfoThresholdP1,
                    0.0, 0.0, "%.5f"
                );
                if(ImGui::IsItemEdited()) {
                    sm.straightUfoThresholdP1 = std::max(sm.straightUfoThresholdP1, 0.0);
                    Mod::get()->setSavedValue<double>(
                        "straightUfoThresholdP1",
                        sm.straightUfoThresholdP1
                    );
                }

                ImGui::Checkbox("Player 2##ufo", &sm.straightUfoP2);
                if(ImGui::IsItemEdited()) {
                    Mod::get()->setSavedValue<bool>("straightUfoP2", sm.straightUfoP2);
                }

                ImGui::PushItemWidth(100.f);
                ImGui::InputDouble(
                    "Y Position Target##p2ufo",
                    &sm.straightUfoTargetP2, 0.0, 0.0, "%.5f"
                );
                if(ImGui::IsItemEdited()) {
                    sm.straightUfoTargetP2 = std::max(sm.straightUfoTargetP2, 0.0);
                    Mod::get()->setSavedValue<double>(
                        "straightUfoTargetP2",
                        sm.straightUfoTargetP2
                    );
                }

                ImGui::InputDouble(
                    "Threshold##p2ufo", &sm.straightUfoThresholdP2,
                    0.0, 0.0, "%.5f"
                );
                if(ImGui::IsItemEdited()) {
                    sm.straightUfoThresholdP2 = std::max(sm.straightUfoThresholdP2, 0.0);
                    Mod::get()->setSavedValue<double>(
                        "straightUfoThresholdP2",
                        sm.straightUfoThresholdP2
                    );
                }
                ImGui::EndPopup();
            }

            ImGui::Checkbox("Autoclicker P1", &sm.autoclickerP1);
            if(ImGui::IsItemEdited()) {
                sm.autoclickerTimerP1 = INT_MAX;
            }

            ImGui::SameLine();
            if(ImGui::ArrowButton("lep", ImGuiDir_Right))
                ImGui::OpenPopup("autoclicker p1 options");

            if(ImGui::BeginPopup("autoclicker p1 options")) {
                ImGui::PushItemWidth(100.f);
                ImGui::InputInt(
                    "Click every frames##p1", &sm.autoclickerEveryP1, 0,
                    0
                );
                if(ImGui::IsItemEdited()) {
                    sm.autoclickerEveryP1 = std::max(sm.autoclickerEveryP1, 0);
                }

                ImGui::InputInt("Hold for frames##p1", &sm.autoclickerHoldP1, 0, 0);
                if(ImGui::IsItemEdited()) {
                    sm.autoclickerHoldP1 = std::max(sm.autoclickerHoldP1, 1);
                }

                ImGui::Checkbox("Swift##autoclickP1", &sm.autoclickerSwiftP1);
                ImGui::EndPopup();
            }

            ImGui::Checkbox("Autoclicker P2", &sm.autoclickerP2);
            if(ImGui::IsItemEdited()) {
                sm.autoclickerTimerP2 = INT_MAX;
            }

            ImGui::SameLine();
            if(ImGui::ArrowButton("wer", ImGuiDir_Right))
                ImGui::OpenPopup("autoclicker p2 options");

            if(ImGui::BeginPopup("autoclicker p2 options")) {
                ImGui::PushItemWidth(100.f);
                ImGui::InputInt(
                    "Click every frames##p2", &sm.autoclickerEveryP2, 0,
                    0
                );
                if(ImGui::IsItemEdited()) {
                    sm.autoclickerEveryP2 = std::max(sm.autoclickerEveryP2, 0);
                }

                ImGui::InputInt("Hold for frames##p2", &sm.autoclickerHoldP2, 0, 0);
                if(ImGui::IsItemEdited()) {
                    sm.autoclickerHoldP2 = std::max(sm.autoclickerHoldP2, 1);
                }

                ImGui::Checkbox("Swift##autoclickP2", &sm.autoclickerSwiftP2);
                ImGui::EndPopup();
            }

            ImGui::Checkbox("Noclip", &sm.noclip);

            ImGui::SameLine();
            if(ImGui::ArrowButton("3t0", ImGuiDir_Right))
                ImGui::OpenPopup("noclip options");

            if(ImGui::BeginPopup("noclip options")) {
                ImGui::Checkbox("Player 1##noclip", &sm.noclipP1);
                ImGui::Checkbox("Player 2##noclip", &sm.noclipP2);
                ImGui::EndPopup();
            }

            ImGui::Checkbox("Auto Swift", &sm.autoSwift);

            ImGui::Checkbox("Extra Clicks", &sm.extraClick);

            ImGui::SameLine();
            if(ImGui::ArrowButton("88d", ImGuiDir_Right))
                ImGui::OpenPopup("extra click options");

            if(ImGui::BeginPopup("extra click options")) {
                ImGui::PushItemWidth(100.f);
                ImGui::InputInt("Amount##extraclicks", &sm.extraClickAmount, 0, 0);
                ImGui::EndPopup();
            }
            ImGui::EndTabItem();
        }

        if(ImGui::BeginTabItem("Visual")) {
#ifndef GEODE_IS_ANDROID
            ImGui::Checkbox("Level Fade In/Out", &sm.fadeLevel);
            if(ImGui::IsItemEdited()) {
                Mod::get()->setSavedValue<bool>("fadeLevel", sm.fadeLevel);
            }
            if(ImGui::IsItemHovered()) {
                ImGui::BeginTooltip();
                ImGui::Text("Levels will fade in and out on level start/end.");
                ImGui::Text("For use with renderer.");
                ImGui::EndTooltip();
            }

            ImGui::SameLine();
            if(ImGui::ArrowButton("2qd", ImGuiDir_Right))
                ImGui::OpenPopup("level fade options");

            if(ImGui::BeginPopup("level fade options")) {
                ImGui::PushItemWidth(100.f);
                ImGui::InputDouble(
                    "Fade In##level", &sm.fadeLevelInDuration, 0.0,
                    0.0, "%.2f"
                );
                if(ImGui::IsItemEdited()) {
                    sm.fadeLevelInDuration = std::max(sm.fadeLevelInDuration, 0.0);
                    Mod::get()->setSavedValue<double>(
                        "fadeLevelInDuration",
                        sm.fadeLevelInDuration
                    );
                }

                ImGui::InputDouble(
                    "Fade Out##level", &sm.fadeLevelOutDuration, 0.0,
                    0.0, "%.2f"
                );
                if(ImGui::IsItemEdited()) {
                    sm.fadeLevelOutDuration = std::max(sm.fadeLevelOutDuration, 0.0);
                    Mod::get()->setSavedValue<double>(
                        "fadeLevelOutDuration",
                        sm.fadeLevelOutDuration
                    );
                }
                ImGui::EndPopup();
            }

            ImGui::Checkbox("Audio Fade In/Out", &sm.fadeAudio);
            if(ImGui::IsItemEdited()) {
                Mod::get()->setSavedValue<bool>("fadeAudio", sm.fadeAudio);
            }
            if(ImGui::IsItemHovered()) {
                ImGui::BeginTooltip();
                ImGui::Text("Music will fade in and out on level start/end.");
                ImGui::Text("For use with renderer.");
                ImGui::EndTooltip();
            }

            ImGui::SameLine();
            if(ImGui::ArrowButton("324", ImGuiDir_Right))
                ImGui::OpenPopup("audio fade options");

            if(ImGui::BeginPopup("audio fade options")) {
                ImGui::PushItemWidth(100.f);
                ImGui::InputDouble(
                    "Fade In##audio", &sm.fadeAudioInDuration, 0.0,
                    0.0, "%.2f"
                );
                if(ImGui::IsItemEdited()) {
                    sm.fadeAudioInDuration = std::max(sm.fadeAudioInDuration, 0.0);
                    Mod::get()->setSavedValue<double>(
                        "fadeAudioInDuration",
                        sm.fadeAudioInDuration
                    );
                }

                ImGui::InputDouble(
                    "Fade Out##audio", &sm.fadeAudioOutDuration, 0.0,
                    0.0, "%.2f"
                );
                if(ImGui::IsItemEdited()) {
                    sm.fadeAudioOutDuration = std::max(sm.fadeAudioOutDuration, 0.0);
                    Mod::get()->setSavedValue<double>(
                        "fadeAudioOutDuration",
                        sm.fadeAudioOutDuration
                    );
                }
                ImGui::EndPopup();
            }

            ImGui::Checkbox("Hide Endscreen", &sm.hideEndscreen);
            if(ImGui::IsItemEdited()) {
                Mod::get()->setSavedValue<bool>("hideEndscreen", sm.hideEndscreen);
            }
            if(ImGui::IsItemHovered()) {
                ImGui::BeginTooltip();
                ImGui::Text(
                    "Disables the statistics dropdown after completing a level."
                );
                ImGui::EndTooltip();
            }

            ImGui::Checkbox("Hide New Best", &sm.hideNewBest);
            if(ImGui::IsItemEdited()) {
                Mod::get()->setSavedValue<bool>("hideNewBest", sm.hideNewBest);
            }
#endif

            ImGui::Checkbox("No Death Effect", &sm.noDeathEffect);
            if(ImGui::IsItemEdited()) {
                Mod::get()->setSavedValue<bool>("noDeathEffect", sm.noDeathEffect);
            }

            ImGui::Checkbox("No Effects", &sm.noEffect);
            if(ImGui::IsItemEdited()) {
                Mod::get()->setSavedValue<bool>("noEffect", sm.noEffect);
            }
            if(ImGui::IsItemHovered()) {
                ImGui::BeginTooltip();
                ImGui::Text("Stops most effects from rendering.");
                ImGui::EndTooltip();
            }

            ImGui::Checkbox("Layout Mode", &sm.layoutMode);

            ImGui::SameLine();
            if(ImGui::ArrowButton("4jx", ImGuiDir_Right))
                ImGui::OpenPopup("layout mode options");

            if(ImGui::BeginPopup("layout mode options")) {
                static std::array<float, 3> bg =
                    colorToFloat(sm.layoutModeColorBackground);
                ImGui::ColorEdit3("Background", bg.data());
                if(ImGui::IsItemEdited()) {
                    sm.layoutModeColorBackground = floatToColor(bg.data());
                    Mod::get()->setSavedValue<ccColor3B>(
                        "layoutModeColorBackground", sm.layoutModeColorBackground
                    );
                    ccHSVValue hsv = {0, 0, 0};
                    if(PlayLayer::get())
                        PlayLayer::get()->updateColor(
                            sm.layoutModeColorBackground, 0.0f, 1000, false, 1.0f, hsv, 0, false, nullptr, 0, 0
                        );
                }

                static std::array<float, 3> ground =
                    colorToFloat(sm.layoutModeColorGround);
                ImGui::ColorEdit3("Ground", ground.data());
                if(ImGui::IsItemEdited()) {
                    sm.layoutModeColorGround = floatToColor(ground.data());
                    Mod::get()->setSavedValue<ccColor3B>(
                        "layoutModeColorGround",
                        sm.layoutModeColorGround
                    );
                    ccHSVValue hsv = {0, 0, 0};
                    if(PlayLayer::get())
                        PlayLayer::get()->updateColor(
                            sm.layoutModeColorBackground, 0.0f, 1001, false, 1.0f, hsv, 0, false, nullptr, 0, 0
                        );
                }

                ImGui::EndPopup();
            }

            ImGui::Checkbox("Restart First Frame", &sm.restartFirstFrame);
            if(ImGui::IsItemHovered()) {
                ImGui::BeginTooltip();
                ImGui::Text(
                    "Useful for rendering levels that break on the first "
                    "attempt."
                );
                ImGui::EndTooltip();
            }

            ImGui::Checkbox("Stacked Orb Optimization", &sm.optimizeStackedOrbs);
            if(ImGui::IsItemHovered()) {
                ImGui::BeginTooltip();
                ImGui::Text("Clicking multiple orbs in a frame will only trigger one effect.");
                ImGui::EndTooltip();
            }
            if(ImGui::IsItemEdited()) {
                Mod::get()->setSavedValue<bool>("optimizeStackedOrbs", sm.optimizeStackedOrbs);
            }
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
    ImGui::End();
}
