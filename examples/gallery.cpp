#include <pshon/ui/ui.hpp>

void gallery() {
    if (ImGui::Begin("Components")) {
        pshon::ui::button("Save");
        pshon::ui::item_tooltip("Save changes");
        bool enabled = true;
        ImGui::Checkbox("Enabled", &enabled);
        pshon::ui::progress(0.5f, "Processing");
        if (pshon::ui::button("Reset")) ImGui::OpenPopup("Confirm");
        pshon::ui::confirm("Confirm", "Reset settings?");
        ImGui::SameLine();
        pshon::ui::button("Remove", {}, false);
        pshon::ui::item_tooltip("Select an item", ImGuiHoveredFlags_AllowWhenDisabled);
    }
    ImGui::End();
}
