#include "gallery.hpp"
#include <pshon/ui/ui.hpp>

void gallery(gallery_state_t& state) {
    using namespace pshon::ui;
    if (ImGui::Begin("Components") && ImGui::BeginTabBar("Pages")) {
        if (ImGui::BeginTabItem("Settings")) {
            settings_panel("Display name", state.name, sizeof(state.name), state.enabled);
            if (button("Save")) state.saved = true;
            item_tooltip("Save changes");
            ImGui::SameLine();
            if (button("Reset")) ImGui::OpenPopup("Confirm");
            if (confirm("Confirm", "Reset settings?")) state = {};
            notice("saved", "Settings saved", state.saved);
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Diagnostics")) {
            diagnostic("Dear ImGui", ImGui::GetVersion());
            progress(0.5f, "Processing");
            button("Remove", {}, false);
            item_tooltip("Select an item", ImGuiHoveredFlags_AllowWhenDisabled);
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
    ImGui::End();
}
