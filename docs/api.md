# Themes and widgets

Call on the UI thread with the host context current. Use ImGui 1.92.8 or 1.93.0 with matching headers and compile definitions throughout.

Supply all theme_t fields in logical pixels. make_style returns a fresh dark or light ImGuiStyle. Window and child corners share a radius. Set application colors, border sizes and font policy on the result. Call ScaleAllSizes once on each fresh style when DPI changes. Set FontScaleDpi according to the host font strategy. Assign the result to ImGui::GetStyle() before NewFrame.

    auto style = pshon::ui::make_style({true, 6, 5, 6, 8, 5, 5, {12,10}, {9,5}, {9,7}, {7,4}});
    style.Colors[ImGuiCol_Button] = ImVec4(0.2f, 0.3f, 0.6f, 1);
    style.ScaleAllSizes(scale);
    style.FontScaleDpi = scale;
    ImGui::GetStyle() = style;

Inside a window, button returns native activation, respects parent disabled scopes and uses normal ImGui IDs and keyboard navigation. Supply a valid UTF-8 label and a unique ID. Zero size uses native sizing.

Call item_tooltip immediately after the item. Pass ImGuiHoveredFlags_AllowWhenDisabled for disabled hints. For custom drawing, capture hover first and pass it to hover_tooltip. Disabled text overrides the regular text only when present and disabled. Null text suppresses the hint. Strings are borrowed for the call and displayed literally. Invalid context, frame or stack usage follows ImGui assertion behavior.

apply_theme(dark, positive_scale, accent) resets palette, spacing and font scale before drawing. OpenPopup(id) then call confirm(id, message) every frame for a modal returning true on OK. progress(fraction, status) displays a 0..1 bar and literal text. Use native ImGui inputs, tabs and checkboxes in the same context.

settings_panel draws a bordered block with a toggle and text input. Keep the mutable NUL-terminated buffer and enabled flag in caller state. diagnostic displays a literal label and value. notice takes a unique ID, message and caller-owned visibility flag, clearing the flag on dismissal. The gallery demonstrates native tabs and per-view state.
