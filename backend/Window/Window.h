#pragma once

#include <glad/glad.h>
#include <SDL3/SDL.h>
#include "Camera/Camera.h"
#include "Mesh/Mesh.h"
#include "Shader/Shader.h"
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include "SceneNode/SceneNode.h"
#include <glm/gtc/type_ptr.hpp>
#include "ImGui/implot.h"
#include "Utility/utility.h"
#include <functional>

#define RATIO 0.23
#define LOG_MASSAGE_MAX_SIZE 121
class Camera;
class SceneNode;
extern std::function<void(const char*, char*)> logCallBack;
extern char* logMassage;
class WindowSDL {
private:
    SDL_Window*   window{};
    SDL_GLContext context{};
    int width{}, height{};
    glm::vec3 backGroundColor = glm::vec3(0, 0, 0);
    Shader* pickerShader;
    ImVec4 bg_color;

public:
    char _logMassage[LOG_MASSAGE_MAX_SIZE];
    float deltaTime;
    bool MouseCaptured;
    bool Dragging;
    bool const* state; // Pointer to the state of the keys, used for event handling
    Camera* camera = nullptr;
    
    WindowSDL(bool full_screen = true);// MOTO: window should be for general purpose not only for Scene
    WindowSDL(const WindowSDL&) = delete; // Disable copy constructor
    ~WindowSDL(); // Destructor to clean up resources
    void PollEvents(bool* quit);
    void RenderFrameBuffer() const;
    SceneNode* ExtractNode(float x, float y) const;
    void Render();
    WindowSDL* GetWindowPointer() {return this;}
    SDL_Window* GetNativeWindow() const { return window; }

    float GetWidth() const{ return width; }

    float GetHeight()const{ return height; }

    // void updateState();
    static void logError(const char* massage, char* massages);

    void IInit() const;
    void IRender() const;
    void ISceneInfo() const;
    void ICameraOptions();
    void MeshOptions();
    void INodeOptions();
    void IOpenglOptions() const;
    void ISimulationOptions();
    void IGraph();
    void INavigationPanal();
    void ILog() const;
};