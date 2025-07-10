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
    SDL_SetRelativeMouseMode(SDL_TRUE); // Enable infinite mouse movement for fly camera
    Camera Cam(glm::vec3(0, 0, 6), glm::vec3(0, 0, -1), glm::vec3(0, 1, 0));

    Shader shaderprogram("/home/saros/Cpp/GLSL/shader_one/vert.glsl", "/home/saros/Cpp/GLSL/shader_one/frag.glsl");
    shaderprogram.check_success();
    shaderprogram.use();

    // Texture tex1("sam.jpg");
    // tex1.BindTex(0);
    // shaderprogram.setint("utex", 0);
    // shaderprogram.setint("utex1", 0);

    Object Tri(cubev, nullptr, 5, 36, 0);
    Tri.Pointer(3, GL_FLOAT);
    Tri.Pointer(2, GL_FLOAT);

    Object Light(cubev, nullptr, 5, 36, 0);
    Light.Pointer(3, GL_FLOAT);
    Light.Pointer(2, GL_FLOAT);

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

        shaderprogram.setmat4("transform", transform);
        for (unsigned int i = 0; i < 5; i++)
        {
            // model matrix: from local coordinate to the world coordinate
            Model = glm::mat4(1);
            shaderprogram.setmat4("Model", Model);
            Tri.ArrDraw(shaderprogram);
        }
        win.Swap();
    }
    win.Done();
}
