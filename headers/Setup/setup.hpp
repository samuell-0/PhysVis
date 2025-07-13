#pragma once

#include "Shader/shader.h"
#include "Object/Object.h"
#include <glad/glad.h>
#include <SDL3/SDL.h>
#define STB_IMAGE_IMPLEMENTATION
#include "Loader/stb_image.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include <functional>

inline float getaspect(){
    SDL_DisplayID displayID = SDL_GetPrimaryDisplay();
    const SDL_DisplayMode* mode = SDL_GetCurrentDisplayMode(displayID);

    if (!mode) {
        SDL_Log("SDL_GetCurrentDisplayMode Error: %s", SDL_GetError());
    } else {
        int width = mode->w;
        int height = mode->h;
        std::cout << "w " << width << " h " << height << std::endl;
    }
    return static_cast<float>(mode->w) / static_cast<float>(mode->h);
}
// -----------------------------------------------------------------------------
// Camera class
// -----------------------------------------------------------------------------
class WindowSDL;
class Camera {
private:
    float CamSpeed    = 2.5f;
    float pitch       = 0.0f;
    float yaw         = 0.0f;
    float sensitivity = 0.1f;
    float fov         = 45.0f;
    float aspect;
    glm::vec3 CamPos;
    glm::vec3 TarPos;
    glm::vec3 Up;
    WindowSDL* window;

public:
    Camera(const glm::vec3& camPos,
           const glm::vec3& target,
           const glm::vec3& up,
           WindowSDL* win)
        : CamPos(camPos), TarPos(glm::normalize(target)), Up(up), window(win)
    {
        aspect = getaspect();
        updateDirection();
        window->SetCamera(this);
        
    }

    // Process SDL events for camera control
    void ProcessEvent(const SDL_Event& event, bool& quit) {
        switch (event.type) {
        case SDL_EVENT_QUIT:
            quit = true;
            break;
        case SDL_EVENT_MOUSE_WHEEL:
            fov -= event.wheel.y;
            fov = glm::clamp(fov, 1.0f, 45.0f);
            break;
        case SDL_EVENT_MOUSE_MOTION:
            if (window->GetMouseState()){
            yaw   -= event.motion.xrel * sensitivity;
            pitch -= event.motion.yrel * sensitivity;
            pitch = glm::clamp(pitch, -89.0f, 89.0f);
            }
            updateDirection();
            break;
        // case SDL_EVENT_MOUSE_BUTTON_DOWN:
        //     if (event.button.clicks == 2)

        default:
            break;
        }
    }

    // Update camera movement using SDL3's keyboard state (bool array)
    void UpdateMovement(const bool* state, float delta) {
        glm::vec3 front = glm::normalize(TarPos);
        glm::vec3 right = glm::normalize(glm::cross(front, Up));

        if (state[SDL_SCANCODE_A] || state[SDL_SCANCODE_LEFT])  CamPos -= right * CamSpeed * delta;
        if (state[SDL_SCANCODE_D] || state[SDL_SCANCODE_RIGHT]) CamPos += right * CamSpeed * delta;
        if (state[SDL_SCANCODE_W])                              CamPos += front * CamSpeed * delta;
        if (state[SDL_SCANCODE_S])                              CamPos -= front * CamSpeed * delta;
        if (state[SDL_SCANCODE_UP])                             CamPos = CamPos + CamSpeed * delta * Up;
        if (state[SDL_SCANCODE_DOWN])                           CamPos = CamPos - CamSpeed * delta * Up;
        if (state[SDL_SCANCODE_ESCAPE] || state[SDL_SCANCODE_Q]) exit(0);
    }

    // Return combined projection-view matrix
    glm::mat4 GetTransform() const {
        glm::mat4 proj = glm::perspective(glm::radians(fov), aspect, 0.1f, 1000.0f);
        glm::mat4 view = glm::lookAt(CamPos, CamPos + TarPos, Up);
        // return proj * view;
        return glm::perspective(glm::radians(fov), aspect, 0.1f, 1000.0f) * glm::lookAt(CamPos, CamPos + TarPos, Up);
    }

private:
    void updateDirection() {

        TarPos.z = -cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        TarPos.y = -sin(glm::radians(pitch));
        TarPos.x = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

        // TarPos.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        // TarPos.y = sin(glm::radians(pitch));
        // TarPos.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
        TarPos   = glm::normalize(TarPos);
    }
};

// -----------------------------------------------------------------------------
// Texture loader class
// -----------------------------------------------------------------------------
class Texture {
private:
    int width{}, height{}, nrChannels{};
    GLuint tex{};

public:
    Texture(const char* path) {
        unsigned char* data = stbi_load(path, &width, &height, &nrChannels, 0);
        if (!data) {
            std::cerr << "Failed to load texture: " << path << std::endl;
            return;
        }

        GLenum format = GL_RGB;
        if (nrChannels == 1) format = GL_RED;
        else if (nrChannels == 3) format = GL_RGB;
        else if (nrChannels == 4) format = GL_RGBA;

        glGenTextures(1, &tex);
        glBindTexture(GL_TEXTURE_2D, tex);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        stbi_image_free(data);
    }

    ~Texture() {
        if (tex) glDeleteTextures(1, &tex);
    }

    void Bind(int unit = 0) const {
        glActiveTexture(GL_TEXTURE0 + unit);
        glBindTexture(GL_TEXTURE_2D, tex);
    }
};

// -----------------------------------------------------------------------------
// SDL + OpenGL + ImGui window wrapper
// -----------------------------------------------------------------------------
class WindowSDL {
private:
    SDL_Window*   window{};
    SDL_GLContext context{};
    int width{}, height{};
    bool MouseCaptured = false;
    bool Dragging = false;
    Camera* camera = nullptr;
    float mouse_x;
    float mouse_y;

public:
    WindowSDL() {
        // if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        //     SDL_Log("SDL_Init Error: %s", SDL_GetError());
        //     std::exit(-1);
        // }
        if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD))
        {
            printf("Error: SDL_Init(): %s\n", SDL_GetError());
            std::exit(-1);
        }

        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
        SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1);
        SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 4);


        window = SDL_CreateWindow("SDL OpenGL", 1000, 700, SDL_WINDOW_OPENGL | SDL_WINDOW_FULLSCREEN);
        if (!window) {
            SDL_Log("SDL_CreateWindow Error: %s", SDL_GetError());
            std::exit(-1);
        }

        context = SDL_GL_CreateContext(window);
        SDL_GL_MakeCurrent(window, context);
        SDL_GL_SetSwapInterval(1); // Enable VSync

        if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
            std::cerr << "Failed to initialize GLAD" << std::endl;
            std::exit(-1);
        }

        // Initial viewport & dimensions
        SDL_GetWindowSize(window, &width, &height);
        glViewport(0, 0, width, height);

        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        auto& io = ImGui::GetIO(); (void)io;
        // io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
        ImGui::StyleColorsDark();

        ImGui_ImplSDL3_InitForOpenGL(window, context);
        ImGui_ImplOpenGL3_Init("#version 330 core");

        glEnable(GL_MULTISAMPLE);
        glEnable(GL_DEPTH_TEST);
        SDL_ShowWindow(window);
    }

    ~WindowSDL() {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();
        if (context) SDL_GL_DestroyContext(context);
        if (window) SDL_DestroyWindow(window);
        SDL_Quit();
    }

    bool GetMouseState() const {
        return MouseCaptured;
    }

    bool GetDoubleState() const {
        return Dragging;
    }

    void SetCamera(Camera* cam) {
        camera = cam;
    }

    // Poll and dispatch events
    void PollEvents(bool& quit) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL3_ProcessEvent(&event);
            // if (event.type == SDL_EVENT_WINDOW_RESIZED) {
            //     SDL_GetWindowSize(window, &width, &height);
            //     glViewport(0, 0, width, height);
            // }

            //if "m" is touched mouse capture is toggled
            if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_M) {
                MouseCaptured = !MouseCaptured;
                if (MouseCaptured) {
                    SDL_SetWindowRelativeMouseMode(this->GetNativeWindow(), true);
                }
                else {
                    SDL_SetWindowRelativeMouseMode(this->GetNativeWindow(), false);
                }
            }
            
            if (event.type == SDL_EVENT_MOUSE_MOTION) {
                if (!MouseCaptured) {
                    mouse_x = event.motion.x;
                    mouse_y = event.motion.y;
                }
                else if (camera) {
                    camera->ProcessEvent(event, quit);
                }
            }

            // if (MouseCaptured && userEventHandler) userEventHandler(event, quit);
        }
    }

    void SwapBuffers() {
        SDL_GL_SwapWindow(window);
    }

    WindowSDL* GetWinowPointer() {
        return this;
    }

    SDL_Window* GetNativeWindow() const { return window; }
    int GetWidth() const  { return width; }
    int GetHeight() const { return height; }

    // Hook for user to handle events not consumed by ImGui
    std::function<void(const SDL_Event&, bool&)> userEventHandler;
};

// Usage example:
//
// WindowSDL win;
// Camera camera({0,0,3}, {0,0,-1}, {0,1,0});
// bool quit = false;
// Uint64 last = SDL_GetTicks();
//
// win.userEventHandler = [&](const SDL_Event& e, bool& q){ camera.ProcessEvent(e,q); };
//
// while (!quit) {
//     win.PollEvents(quit);
//     Uint64 now = SDL_GetTicks();
//     float delta = (now - last) / 1000.0f;
//     last = now;
//
//     const bool* keys = SDL_GetKeyboardState(nullptr);
//     camera.UpdateMovement(keys, delta);
//
//     // render here using camera.GetTransform()
//     win.SwapBuffers();
// }
