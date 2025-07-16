#include "Shader/Shader.h"
#include "Object/Object.h"
#include <glad/glad.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <imgui_panel/imgui_manager.hpp>
#include "Window/Window.h"
#include "Camera/Camera.h"

// Rearranged into 8 columns, with a space after every 6 rows
float vertices[] = {
    -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,
    0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
    0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
    0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
    -0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,

    -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
    0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f,
    0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
    0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
    -0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
    -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,

    -0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
    -0.5f, 0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
    -0.5f, -0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    -0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,

    0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
    0.5f, 0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
    0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
    0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
    0.5f, -0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,

    -0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f,
    0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 1.0f,
    0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
    0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
    -0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f,

    -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
    0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f,
    0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
    0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
    -0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
    -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f};

glm::mat4 transform = glm::mat4(1);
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
int main()
{
    WindowSDL win = WindowSDL(false);
    ISetMainWindowSize(win.GetWidth(), win.GetHeight());

    // SDL_WarpMouseInWindow(win.GetNativeWindow(), win.GetWidth() / 2, win.GetWidth() / 2);
    
    Camera Cam(glm::vec3(0, 0, 6), glm::vec3(0, 0, -1), glm::vec3(0, 1, 0), win.GetWinowPointer());
    Shader LightingSP("/home/saros/Cpp/GLSL/Lighting/Lvert.glsl", "/home/saros/Cpp/GLSL/Lighting/Lfrag.glsl");
    LightingSP.check_success();
    LightingSP.use();

    LightingSP.setfloatv3("LigColor", 1.0f, 1.0f, 1.0f);
    LightingSP.setfloatv3("ObjColor", 1.0f, 0.5f, 0.31f);

    Shader SourceSP("/home/saros/Cpp/GLSL/Source/Svert.glsl", "/home/saros/Cpp/GLSL/Source/Sfrag.glsl");
    SourceSP.check_success();

    Object Tri(vertices, nullptr, 8, 36, 0);
    Tri.Pointer(3, GL_FLOAT);
    Tri.Pointer(3, GL_FLOAT);
    Tri.Pointer(2, GL_FLOAT);

    Object Sam(Tri);
    // Sam.Pointer(3, GL_FLOAT);
    // Sam.Pointer(3, GL_FLOAT);
    // Sam.Pointer(2, GL_FLOAT);
    Sam.Traslate(glm::vec3(1, 1, 1));

    Object Light(vertices, nullptr, 8, 36, 0);
    Light.Pointer(3, GL_FLOAT);
    Light.Pointer(3, GL_FLOAT);
    Light.Pointer(2, GL_FLOAT);
    Light.Rotate(30, glm::normalize(glm::vec3(1, 3, 2))).Traslate(glm::vec3(3, 3, 3));


    glm::vec LightPos = Light.getPos();
    LightingSP.use();
    LightingSP.setfloatv3("LightPos", LightPos.x, LightPos.y, LightPos.z);

    bool quit = false;
    SDL_Event e;
    glClearColor(0.05, 0.05, 0.08, 1.0);
    Uint64 last = SDL_GetTicks();
    
    // win.userEventHandler = [&](const SDL_Event& e, bool& q){ 
    //     Cam.ProcessEvent(e,q); 
    // };
    while (!quit)
    {
        win.PollEvents(quit);

        Uint64 now     = SDL_GetTicks();
        float   delta  = (now - last) / 1000.0f;
        last           = now;

        const bool* keys = SDL_GetKeyboardState(nullptr);

        Cam.UpdateMovement(keys, delta);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        {
        transform = Cam.GetTransform();

        LightingSP.use();
        LightingSP.setmat4("transform", transform);
        Tri.ArrDraw();
        Sam.ArrDraw();
        
        SourceSP.use();
        SourceSP.setmat4("transform", transform);
        Light.ArrDraw();
        IInit();
        ITest();
        IRender();

        }
        win.SwapBuffers();;
    }
    win.Close();
}
