#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include <pshon/ui/ui.hpp>
#include <imgui_internal.h>
#include <string>

#include "../examples/gallery.hpp"

TEST_CASE("independent styles and DPI") {
    pshon::ui::theme_t theme{true, 6, 5, 6, 8, 5, 5, {12, 10}, {9, 5}, {9, 7}, {7, 4}};
    auto dark = pshon::ui::make_style(theme);
    dark.ScaleAllSizes(2);
    theme.m_dark = false;
    const auto light = pshon::ui::make_style(theme);
    CHECK(dark.ItemSpacing.x == 18);
    CHECK(light.ItemSpacing.x == 9);
    CHECK(light.FramePadding.y == 5);
    CHECK(light.ChildRounding == 6);
    CHECK(dark.Colors[ImGuiCol_Text].x > light.Colors[ImGuiCol_Text].x);
}

TEST_CASE("host context and disabled scopes") {
    auto* ctx = ImGui::CreateContext();
    auto& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.DisplaySize = {800, 600};
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.BackendFlags |= ImGuiBackendFlags_RendererHasTextures;
    ImGui::NewFrame();
    ImGui::Begin("Test");
    const float alpha = ImGui::GetStyle().Alpha;
    CHECK_FALSE(pshon::ui::button(std::string("100%").c_str(), {100, 30}, false));
    CHECK(ImGui::GetItemRectSize().x == 100);
    CHECK(ImGui::GetStyle().Alpha == alpha);
    ImGui::BeginDisabled();
    CHECK_FALSE(pshon::ui::button("Nested"));
    CHECK(ImGui::GetStyle().Alpha < alpha);
    ImGui::EndDisabled();
    const int windows = ctx->Windows.Size;
    pshon::ui::hover_tooltip(false, false, "hidden", nullptr);
    pshon::ui::hover_tooltip(true, true, nullptr, nullptr);
    CHECK_FALSE(ImGui::IsItemActive());
    CHECK(ctx->Windows.Size == windows);
    pshon::ui::hover_tooltip(true, true, "normal", "100% disabled");
    CHECK(ctx->Windows.Size == windows + 1);
    ImGui::End();
    gallery_state_t state;
    gallery(state);
    CHECK(state.enabled);
    ImGui::Render();
    CHECK(ImGui::GetCurrentContext() == ctx);
    ImGui::DestroyContext(ctx);
}
