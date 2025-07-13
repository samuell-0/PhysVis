#include "Shader/shader.h"
#include "Object/Object.h"
#include <glad/glad.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Setup/setup.hpp"
#include <iostream>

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

int main()
{
    WindowSDL win = WindowSDL();
    // SDL_WarpMouseInWindow(win.getwindow(), 1280 / 2, 720 / 2);
    // Enable infinite mouse movement for fly camera
    // SDL_SetWindowRelativeMouseMode(win.GetNativeWindow(), true);
    Camera Cam(glm::vec3(0, 0, 6), glm::vec3(0, 0, -1), glm::vec3(0, 1, 0));

    Shader LightingSP("/home/saros/Cpp/GLSL/Lighting/Lvert.glsl", "/home/saros/Cpp/GLSL/Lighting/Lfrag.glsl");
    LightingSP.check_success();
    LightingSP.use();

    LightingSP.setfloatv3("LigColor", 1.0f, 1.0f, 1.0f);
    LightingSP.setfloatv3("ObjColor", 1.0f, 0.5f, 0.31f);

    Shader SourceSP("/home/saros/Cpp/GLSL/Source/Svert.glsl", "/home/saros/Cpp/GLSL/Source/Sfrag.glsl");
    SourceSP.check_success();

    // Texture tex1("sam.jpg");
    // tex1.BindTex(0);
    // LightingSP.setint("utex", 0);
    // LightingSP.setint("utex1", 0);

    Object Tri(vertices, nullptr, 8, 36, 0);
    Tri.Pointer(3, GL_FLOAT);
    Tri.Pointer(3, GL_FLOAT);
    Tri.Pointer(2, GL_FLOAT);

    Object Light(vertices, nullptr, 8, 36, 0, SourceSP.GetShader());
    Light.Pointer(3, GL_FLOAT);
    Light.Pointer(3, GL_FLOAT);
    Light.Pointer(2, GL_FLOAT);
    Light.Rotate(30, glm::normalize(glm::vec3(1, 3, 2))).Traslate(glm::vec3(3, 3, 3));

    glm::vec LightPos = Light.getPos();
    LightingSP.use();
    LightingSP.setfloatv3("LightPos", LightPos.x, LightPos.y, LightPos.z);

    bool quit = false;
    SDL_Event e;
    glClearColor(0.2, 0.2, 0.2, 1.0);
    Uint64 last = SDL_GetTicks();
    
    win.userEventHandler = [&](const SDL_Event& e, bool& q){ 
        Cam.ProcessEvent(e,q); 
    };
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

        LightingSP.setmat4("transform", transform);
        SourceSP.setmat4("transform", transform);

        Tri.ArrDraw();
        Light.ArrDraw();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();                    // <-- Only once per frame

        // --- Your ImGui code here ---
        ImGui::Begin("Control Panel");
        ImGui::Text("Hello, world!");
        ImGui::TextColored(ImVec4(1,0,0,1), "Red Text!");
        ImGui::TextWrapped("This text will wrap inside the window width.");
        if (ImGui::Button("Click me"))
        {
            // This block runs when button is clicked
            printf("Button clicked!\n");
        }
        static char buf[128] = "";
        ImGui::InputText("Input Text", buf, sizeof(buf));
        static int item_current = 0;
        const char* items[] = { "Apple", "Banana", "Cherry" };
        ImGui::Combo("Fruits", &item_current, items, IM_ARRAYSIZE(items));
        ImGui::Text("Hover me");
        if (ImGui::IsItemHovered())
            ImGui::SetTooltip("This is a helpful tooltip.");

        ImGui::End();
        // ----------------------------

        ImGui::Render();                      // <-- Only once per frame
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        }
        win.SwapBuffers();;
    }
}
