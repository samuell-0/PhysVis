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

#define RATIO 0.23
class Camera;
class SceneNode;

class WindowSDL {
private:
    unsigned int pickingFBO;
    unsigned int pickingTexture;
    unsigned int depthRBO;
    SDL_Window*   window{};
    SDL_GLContext context{};
    int width{}, height{};
    glm::vec3 backGroundColor = glm::vec3(0, 0, 0);
    Camera* camera = nullptr;
    Shader* pickerShader;
    void INodeTree(SceneNode* node, ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow |
                                                                ImGuiTreeNodeFlags_OpenOnDoubleClick | 
                                                                ImGuiTreeNodeFlags_SpanAvailWidth);

public:
    float deltaTime;
    bool MouseCaptured;
    bool Dragging;
    bool const* state; // Pointer to the state of the keys, used for event handling
    SceneNode* selectedNode;

    WindowSDL(bool full_screen = true);
    WindowSDL(const WindowSDL&) = delete; // Disable copy constructor
    ~WindowSDL(); // Destructor to clean up resources
    void PollEvents(bool& quit);
    void RenderFrameBuffer() const;
    SceneNode* ExtractNode(float x, float y) const;
    void SetCamera(Camera* cam){camera = cam;}
    void Draw();
    WindowSDL* GetWindowPointer() {return this;}
    SDL_Window* GetNativeWindow() const { return window; }

    float GetWidth() const{ return width; }

    float GetHeight()const{ return height; }

    // void updateState();

    void IInit() const;
    void IRender() const;
    void ISceneInfo() const;
    void ICameraOptions();
    void MeshOptions();
    void INodeOptions();
    void IOpenglOptions() const;
    void IColorOptions();
    void ISimulationOptions();
    void IGraph();
    void PopNodeOptions() const;
    void ILog() const;
    void ITest();
};