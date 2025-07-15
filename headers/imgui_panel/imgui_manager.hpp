
#pragma once
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_opengl3.h"

void IInit(){
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
    ImGui::SetWindowPos(ImVec2(300, 300), ImGuiCond(1));
    ImGui::Begin("Control Panel");
}

void IRender(){
    ImGui::End();
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void ITest(){
    ImGui::Text("Hello, world!");
    ImGui::TextColored(ImVec4(1,0,0,1), "Red Text!");
    ImGui::TextWrapped("This text will wrap inside the window width.");
    static char buf[128] = "";
    ImGui::InputText("Input Text", buf, sizeof(buf));
    static int item_current = 0;
    const char* items[] = { "Apple", "Banana", "Cherry" };
    ImGui::Combo("Fruits", &item_current, items, IM_ARRAYSIZE(items));
    ImGui::Text("Hover me");
    if (ImGui::IsItemHovered())
        {ImGui::SetTooltip("This is a helpful tooltip.");}
    ImGui::ArrowButton("down?", ImGuiDir(3));
    

}
