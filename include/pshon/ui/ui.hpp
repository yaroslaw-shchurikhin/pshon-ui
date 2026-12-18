#pragma once

#include <imgui.h>

namespace pshon::ui {

struct theme_t {
    bool m_dark;
    float m_window_radius;
    float m_frame_radius;
    float m_popup_radius;
    float m_scrollbar_radius;
    float m_grab_radius;
    float m_tab_radius;
    ImVec2 m_window_padding;
    ImVec2 m_frame_padding;
    ImVec2 m_item_spacing;
    ImVec2 m_cell_padding;
};

ImGuiStyle make_style(const theme_t& theme);
bool button(const char* label, ImVec2 size = {}, bool enabled = true);
void item_tooltip(const char* text, ImGuiHoveredFlags flags = ImGuiHoveredFlags_None);
void hover_tooltip(bool hovered, bool disabled, const char* text, const char* disabled_text);

}

namespace pshon::ui {
void apply_theme(bool dark, float scale, ImVec4 accent);
bool confirm(const char* id, const char* message);
void progress(float fraction, const char* status);
}

namespace pshon::ui {
void settings_panel(const char* label, char* text, size_t capacity, bool& enabled);
void diagnostic(const char* label, const char* value);
void notice(const char* id, const char* message, bool& visible);
}
