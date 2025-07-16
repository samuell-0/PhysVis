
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

void IChild(int width){
    ImGui::BeginChild(ImGuiID(12), ImVec2(width, 100), ImGuiChildFlags(true), ImGuiChildFlags(true));
    ImGui::EndChild();
}
void structureInfoWindow(int width){
    ImGui::BeginChild("info", ImVec2(width, 80), ImGuiChildFlags(true), ImGuiChildFlags(true));
    ImGui::Text("Number of objects: "); ImGui::SameLine(150, 1); ImGui::Text("100");
    ImGui::Text("Number of triangles: "); ImGui::SameLine(150, 1); ImGui::Text("100");
    ImGui::Text("Number of vertices: "); ImGui::SameLine(150, 1); ImGui::Text("100");
    ImGui::Text("FPS: "); ImGui::SameLine(150, 1); ImGui::Text("60");
    ImGui::EndChild();
}
void cameraWindow(int width){
    ImGui::BeginChild("camera", ImVec2(width, 120), ImGuiChildFlags(true), ImGuiChildFlags(true));
    static int item_current = 0;
    const char* items[] = { "Camera 1", "Camera 2", "Camera 3" };
    ImGui::Combo("Select Camera", &item_current, items, IM_ARRAYSIZE(items));

    ImGui::BeginChild("camera info", ImVec2(width - 100, 85), ImGuiChildFlags(true), ImGuiChildFlags(true));
    ImGui::Text("Here goes camera info: ");
    ImGui::EndChild();

    ImGui::SameLine(width - 90, 1);
    ImGui::BeginGroup();
    ImGui::Button("Use", ImVec2(60, 25));
    ImGui::Button("Delete", ImVec2(60, 25));
    ImGui::Button("Options", ImVec2(60, 25));
    ImGui::EndGroup();
    ImGui::EndChild();
    
}
void objectWindow(int width){
    ImGui::BeginChild("object", ImVec2(width, 120), ImGuiChildFlags(true), ImGuiChildFlags(true));
    static int item_current = 0;
    const char* items[] = { "Object 1", "Object 2", "Object 3" };
    ImGui::Combo("Select Object", &item_current, items, IM_ARRAYSIZE(items));

    ImGui::BeginChild("object info", ImVec2(width - 100, 85), ImGuiChildFlags(true), ImGuiChildFlags(true));
    ImGui::Text("Here goes object info: ");
    ImGui::EndChild();

    ImGui::SameLine(width - 90, 1);
    ImGui::BeginGroup();
    ImGui::Button("Save", ImVec2(60, 25));
    ImGui::Button("Delete", ImVec2(60, 25));
    ImGui::Button("Options", ImVec2(60, 25));
    ImGui::EndGroup();
    ImGui::EndChild();
}
void openglOptions(int width){
    ImGui::BeginChild("opengl", ImVec2(width, 80), ImGuiChildFlags(true), ImGuiChildFlags(true));

    ImGui::Button("option 1", ImVec2(60, 25)); ImGui::SameLine(70, 10);
    ImGui::Button("option 2", ImVec2(60, 25));
    ImGui::Button("option 3", ImVec2(60, 25));ImGui::SameLine(70, 10);
    ImGui::Button("option 4", ImVec2(60, 25));

    ImGui::EndChild();
}
void colorOptions(int width){
    ImGui::BeginChild("colors", ImVec2(width, 60), ImGuiChildFlags(true), ImGuiChildFlags(true));

    static ImVec4 bg_color = ImVec4(0, 0, 0, 1);
    static ImVec4 light_color = ImVec4(0, 0, 0, 1);

    ImGui::ColorEdit3("BG color", (float*)&bg_color);
    ImGui::ColorEdit3("Light color", (float*)&light_color);

    ImGui::EndChild();
}
void simulationOptions(int width){
    ImGui::BeginChild("simulation", ImVec2(width, 100), ImGuiChildFlags(true), ImGuiChildFlags(true));
    static bool on = false;
    static float dt = 1;
    static const char* mes = "Play";

    ImGui::SliderFloat("dt", &dt, 0.0f, 1.0f); 
    
    if (ImGui::Button(mes, ImVec2(width, 30))){
        on = !on;
        if (on) mes = "Stop";
        else mes = "Play";
        }
    ImGui::Button("Load", ImVec2((width-30)/2, 30)); ImGui::SameLine((width+30)/2, 1);
    ImGui::Button("Save", ImVec2((width-30)/2, 30));
    ImGui::EndChild();
}
void Graph(int width){
    ImGui::BeginChild("graph", ImVec2(width, 100), ImGuiChildFlags(true), ImGuiChildFlags(true));
    const float values[12] = {1.3f, 4.90f, 3.4f, 1.1f, 2.0f, 7.1f, 0.9f, 8.1f, 3.6f, 2.3f, 1.3f, 0.6f};
    // , const char* overlay_text = NULL, float scale_min = FLT_MAX,
    // float scale_max = FLT_MAX, ImVec2 graph_size = ImVec2(0, 0), int stride = sizeof(float)
    static int offset = 0;
    ImGui::PlotLines("graph", values, 12, offset, NULL, FLT_MAX, FLT_MAX, ImVec2(width, 60));
    ImGui::SliderInt("offset", &offset, 0, 12);
    ImGui::EndChild();
}
void Log(int width){
    ImGui::BeginChild("log", ImVec2(width, 100), ImGuiChildFlags(true), ImGuiChildFlags(true));
    ImGui::Text("Here goes debug results: ");
    ImGui::EndChild();
}
void ITest(){

    // std::cout << X << ", " << Y << std::endl;

    int width = 300;
    int height = Y;
    ImVec2 Size = ImVec2(width, Y);
    ImVec2 Pos = ImVec2(X - width, 0);
    ImGui::Begin("Control Panel");
    ImGui::SetWindowPos("Control Panel", Pos, ImGuiCond(1));
    ImGui::SetWindowSize("Control Panel", Size, ImGuiCond(1));

    structureInfoWindow(width);

    cameraWindow(width);

    objectWindow(width);

    openglOptions(width);

    colorOptions(width);

    simulationOptions(width);
    
    Graph(width);

    Log(width);
    
    ImGui::End();

    // bool* show = new bool(true);
    // ImGui::ShowDebugLogWindow(show);
}
