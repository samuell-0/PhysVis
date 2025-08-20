#include "Window/Window.h"

int main(int argc, char* argv[]) {
    WindowSDL window(false);
    
    Camera camera(window);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0);
    bool quit = false;
    while (!quit) {
        window.PollEvents(quit);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        
        window.Render();
    }

    return 0;
}