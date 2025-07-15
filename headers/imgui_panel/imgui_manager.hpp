
#pragma once
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_opengl3.h"
#include <iostream>

int X, Y;

void ISetMainWindowSize(int x, int y){
    X = x;
    Y = y;
}

void IInit(){
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

}

void IRender(){
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void Child(ImVec2 size){
    ImGui::BeginChild(ImGuiID(12), size, ImGuiChildFlags(true), ImGuiChildFlags(true));
    ImGui::EndChild();
}

void ITest(){

    // std::cout << X << ", " << Y << std::endl;

    int width = 300;
    int height = Y;
    ImVec2 Size = ImVec2(width, Y);
    ImVec2 Pos = ImVec2(X - width, 0);
    ImGui::Begin("Control Panel");
    ImGui::SetWindowPos("Control Panel", Pos, ImGuiCond(true));
    ImGui::SetWindowSize("Control Panel", Size, ImGuiCond(true));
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
    ImGui::End();
}
