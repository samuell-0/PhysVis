#include <SDL2/SDL.h>
#include <GL/gl.h>
#include <iostream>
int main(){
    int initialized = SDL_Init(SDL_INIT_VIDEO);
    if (initialized != 0) {
        SDL_Log("Unable to initialize SDL: %s", SDL_GetError());
        return 1;
    }
    SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    //screen = SDL_SetVideoMode(640, 480, 32, SDL_OPENGL);
    SDL_Window* screen;
    screen = SDL_CreateWindow("OpenGL", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 640, 480, SDL_WINDOW_OPENGL|SDL_WINDOW_SHOWN);
    SDL_Renderer* renderer = SDL_CreateRenderer(screen, -1, SDL_RENDERER_ACCELERATED);
    SDL_GLContext context = SDL_GL_CreateContext(screen);
    if (screen == NULL) {
        SDL_Log("Unable to set video mode: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    bool running = true;
    int i = 0;
    while (running){
        i++;
        SDL_Event event;
        SDL_WaitEvent(&event);
        std::cout << i <<std::endl;
        do {
            
            switch (event.type)
            {
            case SDL_QUIT:
                running = false;
                break;
        } 
        } while(SDL_PollEvent(&event));
        

    }
    atexit(SDL_Quit);
    return 0;
}