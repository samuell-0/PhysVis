#include "Shader/shader.h"
#include "Object/Object.h"
#include <glad/glad.h>
#include <SDL2/SDL.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Setup/setup.hpp"
float vertices[] = {
    // first triangle
    -0.5f, -0.5f, 0.0f, 1, 0, 0, 1.0f, 1.0f,
    0.5f, -0.5f, 0.0f, 1, 0, 1, .0f, 1.0f,
    0.5f, 0.5f, 0.0f, 0, 1, 0, .0f, .0f,
    // second triangle
    -0.5f, 0.5f, 0.0f, 0, 0, 0, 1.0f, .0f,
    0.5f, -0.5f, 0.0f, 1, 0, 1, .0f, 1.0f,
    0.5f, 0.5f, 0.0f, 0, 1, 0, .0f, .0f,
    // 0.3f,  0.8f, 0.0f, 1, 1, 1,
};

float cubev[] = {
    -0.5f, -0.5f, -0.5f, 0.0f, 0.0f,
    0.5f, -0.5f, -0.5f, 1.0f, 0.0f,
    0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
    0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
    -0.5f, 0.5f, -0.5f, 0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f, 0.0f, 0.0f,

    -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
    0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
    0.5f, 0.5f, 0.5f, 1.0f, 1.0f,
    0.5f, 0.5f, 0.5f, 1.0f, 1.0f,
    -0.5f, 0.5f, 0.5f, 0.0f, 1.0f,
    -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,

    -0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
    -0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
    -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
    -0.5f, 0.5f, 0.5f, 1.0f, 0.0f,

    0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
    0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
    0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
    0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
    0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
    0.5f, 0.5f, 0.5f, 1.0f, 0.0f,

    -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
    0.5f, -0.5f, -0.5f, 1.0f, 1.0f,
    0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
    0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
    -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,

    -0.5f, 0.5f, -0.5f, 0.0f, 1.0f,
    0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
    0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
    0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
    -0.5f, 0.5f, 0.5f, 0.0f, 0.0f,
    -0.5f, 0.5f, -0.5f, 0.0f, 1.0f};


int main()
{
    Windowsdl win(1280, 720);
    SDL_WarpMouseInWindow(win.getwindow(), 1280 / 2, 720 / 2);
    // SDL_SetRelativeMouseMode(SDL_TRUE); // Enable infinite mouse movement for fly camera
    Camera Cam(glm::vec3(0, 0, 6), glm::vec3(0, 0, -1), glm::vec3(0, 1, 0));

    Shader LightingSP("/home/saros/Cpp/GLSL/Lighting/Lvert.glsl", "/home/saros/Cpp/GLSL/Lighting/Lfrag.glsl");
    LightingSP.check_success();
    LightingSP.use();

    LightingSP.setfloatv3("LigColor", 1.0f, 1.0f, 1.0f);
    LightingSP.setfloatv3("ObjColor", 1.0f, 0.5f, 0.31f);

    // Texture tex1("sam.jpg");
    // tex1.BindTex(0);
    // LightingSP.setint("utex", 0);
    // LightingSP.setint("utex1", 0);

    Object Tri(cubev, nullptr, 5, 36, 0);
    Tri.Pointer(3, GL_FLOAT);
    Tri.Pointer(2, GL_FLOAT);

    Object Light(cubev, nullptr, 5, 36, 0);
    Light.Pointer(3, GL_FLOAT);
    Light.Pointer(2, GL_FLOAT);
    Light.Rotate(30, glm::normalize(glm::vec3(1, 3, 2))).Traslate(glm::vec3(3, 1, 0));
    

    bool quit = false;
    SDL_Event e;
    glClearColor(0.2, 0.2, 0.2, 1.0);
    float time;
    glm::mat4 Model = glm::mat4(1);
    glm::mat4 transform = glm::mat4(1);
    while (!quit)
    {
        Cam.Update(quit);
        time = (float)SDL_GetTicks() / 1000;
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        transform = Cam.GetTransform();

        LightingSP.setmat4("transform", transform);

        Tri.ArrDraw();
        Light.ArrDraw();

        win.Swap();
    }
    win.Done();
}
