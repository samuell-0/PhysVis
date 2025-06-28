#include <iostream>
#include <glad/glad.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>
#include <stdbool.h>
float vertices[] = {
    -0.5f, -0.5f, -0.5f, 1, 0, 0,
    0.5f, -0.5f, .5f, 0, 1, 0,
    .0f, 0.5f, .0f, 0, 0, 1,
};

unsigned int VBO;
unsigned int VAO;
unsigned int vertexshader;
unsigned int fragmentshader;
unsigned int shaderprogram;
const char *vss = "#version 460 core\n"
"layout (location = 0) in vec3 aPos;\n"
"layout (location = 1) in vec3 color;\n"
"out vec3 Color;\n"
"void main(){\n"
"gl_Position = vec4 (aPos.x, aPos.y, aPos.z, 1.0);\n"
"Color = color;\n"
"}\n";
const char *fss = "#version 460 core\n"
"out vec4 FragColor;\n"
"in vec3 Color;\n"
"void main(){FragColor = vec4(Color, 1);}";
int successv;
int successf;
int successp;
char infolog[512];

int main()
{
    SDL_InitSubSystem(SDL_INIT_VIDEO);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1);// 1 to enable and 0 for disabling
    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 4);
    SDL_Window *window = SDL_CreateWindow("SDL OpenGL", -1, -1, 1280, 720, SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);
    SDL_GLContext context = SDL_GL_CreateContext(window);
    SDL_GL_MakeCurrent(window, context);
    gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress);

    glEnable(GL_MULTISAMPLE);

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    std::cout << "size of v: " << sizeof(vertices) << std::endl;


    vertexshader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexshader, 1, &vss, NULL);
    glCompileShader(vertexshader);
    glGetShaderiv(vertexshader, GL_COMPILE_STATUS, &successv);
    if (!successv){
        glGetShaderInfoLog(vertexshader, 512, NULL, infolog);
        std::cout << infolog << std::endl;
    }
    else {
        std::cout << "successv" << std::endl;
    }
    fragmentshader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentshader, 1, &fss, NULL);
    glCompileShader(fragmentshader);
    glGetShaderiv(fragmentshader, GL_COMPILE_STATUS, &successf);
    if (!successf){
        glGetShaderInfoLog(fragmentshader, 512, NULL, infolog);
        std::cout << infolog << std::endl;
    }
    else {
        std::cout << "successf" << std::endl;
    }
    shaderprogram = glCreateProgram();
    glAttachShader(shaderprogram, vertexshader);
    glAttachShader(shaderprogram, fragmentshader);
    glLinkProgram(shaderprogram);
    glGetProgramiv(shaderprogram, GL_LINK_STATUS, &successp);
    if (!successp){
        glGetProgramInfoLog(shaderprogram, 512, NULL, infolog);
        std::cout << infolog << std::endl;
    }
    else {
        std::cout << "successp" << std::endl;
    }

    glUseProgram(shaderprogram);
    glDeleteShader(vertexshader);
    glDeleteShader(fragmentshader);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);
    
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    bool quit = false;
    SDL_Event e;
    glClearColor(0, 0.3, 0.3, 1.0);
    float time = SDL_GetTicks();
    
    while (!quit) {
        while (SDL_PollEvent(&e) != 0) {
            switch (e.type) {
                case SDL_QUIT: quit =  true; break;
            }
        }
        time = SDL_GetTicks();
        std::cout << time << std::endl;
        glClear(GL_COLOR_BUFFER_BIT);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        SDL_GL_SwapWindow(window);
    }
    SDL_GL_DeleteContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();
}
