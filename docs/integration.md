# Integration

Place the module checkout at subprojects/pshon-ui for development. Resolve the host ImGui dependency first. Use one Meson dependency with the same configuration for the backend and widgets. After publication replace the checkout with a wrap-git pinned to the full release commit.

    imgui_dep = dependency('imgui', fallback : ['imgui', 'imgui_dep'])
    ui_dep = dependency('pshon-ui', fallback : ['pshon-ui', 'pshon_ui_dep'])
    executable('demo', 'main.cpp', 'gallery.cpp', dependencies : ui_dep)

Copy examples/gallery.cpp into the host source tree and use that local path in the executable to respect Meson subproject isolation.
Include <pshon/ui/ui.hpp>. Declare void gallery() and call it between NewFrame and Render. See tests/ui.cpp for a complete headless frame.

## PshonHub

Use the SDL3/OpenGL ImGui dependency. Start both palettes from the dark base and override colors in theme.cpp. Keep the strong font and accent colors pushed around the button. Pass the saved hover state after drawing the focus ring.

    const bool pressed = pshon::ui::button(label, size, enabled);
    pshon::ui::hover_tooltip(hovered_any, disabled, o.m_tooltip, o.m_disabled_tooltip);

## X36 Control

Resolve Win32/DX11 first. Use the current dark flag in the theme. Keep profile confirmation and deferred actions in app_gui.cpp.

    const bool remove = pshon::ui::button("Delete", {half, 0}, selected && !is_default);
    if (is_default) {
        pshon::ui::item_tooltip("The Default profile cannot be deleted.", ImGuiHoveredFlags_AllowWhenDisabled);
    }
