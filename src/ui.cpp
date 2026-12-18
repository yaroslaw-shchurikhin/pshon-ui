#include <pshon/ui/ui.hpp>

namespace pshon::ui {

ImGuiStyle make_style(const theme_t& theme) {
    ImGuiStyle style;
    if (theme.m_dark) {
        ImGui::StyleColorsDark(&style);
    } else {
        ImGui::StyleColorsLight(&style);
    }
    style.WindowRounding = style.ChildRounding = theme.m_window_radius;
    style.FrameRounding = theme.m_frame_radius;
    style.PopupRounding = theme.m_popup_radius;
    style.ScrollbarRounding = theme.m_scrollbar_radius;
    style.GrabRounding = theme.m_grab_radius;
    style.TabRounding = theme.m_tab_radius;
    style.WindowPadding = theme.m_window_padding;
    style.FramePadding = theme.m_frame_padding;
    style.ItemSpacing = theme.m_item_spacing;
    style.CellPadding = theme.m_cell_padding;
    return style;
}

bool button(const char* label, ImVec2 size, bool enabled) {
    ImGui::BeginDisabled(!enabled);
    const bool pressed = ImGui::Button(label, size);
    ImGui::EndDisabled();
    return pressed;
}

void item_tooltip(const char* text, ImGuiHoveredFlags flags) {
    if (text && ImGui::IsItemHovered(flags)) {
        ImGui::SetTooltip("%s", text);
    }
}

void hover_tooltip(bool hovered, bool disabled, const char* text, const char* disabled_text) {
    const char* tip = disabled && disabled_text ? disabled_text : text;
    if (hovered && tip) {
        ImGui::SetTooltip("%s", tip);
    }
}

}

namespace pshon::ui {
void apply_theme(bool dark, float scale, ImVec4 accent) {
    auto style = make_style({dark, 6, 5, 6, 8, 5, 5, {16,14}, {10,6}, {10,8}, {8,5}});
    style.Colors[ImGuiCol_Button] = accent;
    style.Colors[ImGuiCol_PlotHistogram] = accent;
    style.ScaleAllSizes(scale);
    style.FontScaleDpi = scale;
    ImGui::GetStyle() = style;
}

bool confirm(const char* id, const char* message) {
    bool accepted = false;
    if (ImGui::BeginPopupModal(id, nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::TextUnformatted(message);
        accepted = ImGui::Button("OK");
        ImGui::SameLine();
        if (ImGui::Button("Cancel") || accepted) ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
    return accepted;
}

void progress(float fraction, const char* status) {
    ImGui::ProgressBar(fraction, ImVec2(-1, 0));
    ImGui::TextUnformatted(status);
}
}

namespace pshon::ui {
void settings_panel(const char* label, char* text, size_t capacity, bool& enabled) {
    ImGui::PushID(label);
    if (ImGui::BeginChild("panel", {0, 0}, ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY)) {
        ImGui::SeparatorText(label);
        ImGui::Checkbox("Enabled", &enabled);
        ImGui::BeginDisabled(!enabled);
        ImGui::InputText("Value", text, capacity);
        ImGui::EndDisabled();
    }
    ImGui::EndChild();
    ImGui::PopID();
}

void diagnostic(const char* label, const char* value) {
    ImGui::TextDisabled("%s", label);
    ImGui::SameLine();
    ImGui::TextUnformatted(value);
}

void notice(const char* id, const char* message, bool& visible) {
    if (!visible) return;
    ImGui::PushID(id);
    if (ImGui::SmallButton("Dismiss")) visible = false;
    ImGui::SameLine();
    ImGui::TextWrapped("%s", message);
    ImGui::PopID();
}
}
