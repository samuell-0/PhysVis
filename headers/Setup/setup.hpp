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

// -----------------------------------------------------------------------------
// Camera class
// -----------------------------------------------------------------------------
class Camera {
private:
    float CamSpeed   = 2.5f;
    float pitch      = 0.0f;
    float yaw        = -90.0f;            // Initialized facing -Z by default
    float sensitivity = 0.1f;             // Fixed typo
    float fov        = 45.0f;
    float aspect;
    glm::vec3 CamPos;
    glm::vec3 TarPos;
    glm::vec3 Up;

public:
    Camera(const glm::vec3& camPos, const glm::vec3& target, const glm::vec3& up)
        : CamPos(camPos), TarPos(glm::normalize(target)), Up(up)
    {
        SDL_Rect disp;
        if (SDL_GetDisplayBounds(0, &disp) != 0) {
            SDL_Log("SDL_GetDisplayBounds Error: %s", SDL_GetError());
        }
        aspect = static_cast<float>(disp.w) / disp.h;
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
            yaw   += event.motion.xrel * sensitivity;
            pitch += event.motion.yrel * sensitivity;
            pitch = glm::clamp(pitch, -89.0f, 89.0f);
            updateDirection();
            break;
        default:
            break;
        }
    }

    // Update camera movement (WASD + arrows)
    void UpdateMovement(const Uint8* state, float delta) {
        glm::vec3 front = glm::normalize(TarPos);
        glm::vec3 right = glm::normalize(glm::cross(front, Up));

        if (state[SDLK_W] || state[SDLK_UP])    CamPos += front * CamSpeed * delta;
        if (state[SDLK_S] || state[SDLK_DOWN])  CamPos -= front * CamSpeed * delta;
        if (state[SDLK_A] || state[SDLK_LEFT])  CamPos -= right * CamSpeed * delta;
        if (state[SDLK_D] || state[SDLK_RIGHT]) CamPos += right * CamSpeed * delta;
        if (state[SDLK_ESCAPE] || state[SDLK_Q]) exit(0);
    }

    // Return combined projection-view matrix
    glm::mat4 GetTransform() const {
        glm::mat4 proj = glm::perspective(glm::radians(fov), aspect, 0.1f, 1000.0f);
        glm::mat4 view = glm::lookAt(CamPos, CamPos + TarPos, Up);
        return proj * view;
    }

private:
    void updateDirection() {
        TarPos.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        TarPos.y = sin(glm::radians(pitch));
        TarPos.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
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

public:
    WindowSDL(int w = 1280, int h = 720, bool fullscreen = false) {
        if (SDL_Init(SDL_INIT_VIDEO) != 0) {
            SDL_Log("SDL_Init Error: %s", SDL_GetError());
            std::exit(-1);
        }

        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
        SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1);
        SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 4);

        Uint32 flags = SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE;
        if (fullscreen) flags |= SDL_WINDOW_FULLSCREEN;

        window = SDL_CreateWindow("SDL OpenGL", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                   flags);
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
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
        ImGui::StyleColorsDark();

        ImGui_ImplSDL3_InitForOpenGL(window, context);
        ImGui_ImplOpenGL3_Init("#version 330 core");

        glEnable(GL_MULTISAMPLE);
        glEnable(GL_DEPTH_TEST);
    }

    ~WindowSDL() {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();
        if (context) SDL_GL_DestroyContext(context);
        if (window) SDL_DestroyWindow(window);
        SDL_Quit();
    }

    void PollEvents(bool& quit) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL3_ProcessEvent(&event);
            if (event.type == SDL_EVENT_WINDOW_RESIZED) {
                SDL_GetWindowSize(window, &width, &height);
                glViewport(0, 0, width, height);
            }
            // Forward to user code
            // userEventHandler(event, quit);
        }
    }

    void SwapBuffers() {
        SDL_GL_SwapWindow(window);
    }

    SDL_Window* GetNativeWindow() const { return window; }

    int GetWidth() const  { return width; }
    int GetHeight() const { return height; }

    // Hook for user to handle non-UI events
    // std::function<void(const SDL_Event&, bool&)> userEventHandler;
};

// Usage example (in your main loop):
// WindowSDL window;
// Camera camera(...);
// bool quit = false;
// while (!quit) {
//     window.PollEvents(quit);
//     camera.ProcessEvent(event, quit);
//     camera.UpdateMovement(SDL_GetKeyboardState(NULL), deltaTime);
//     // ... render scene using camera.GetTransform() ...
//     window.SwapBuffers();
// }
