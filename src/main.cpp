#include "scene.h"
#include "camera.h"
#include "clock.h"

#include <SDL3/SDL.h>

int main(){

    SDL_Window* window;                    // Declare a pointer
    bool done = false;

    SDL_Init(SDL_INIT_VIDEO);              // Initialize SDL3

    // Create an application window with the following settings:
    window = SDL_CreateWindow(
        "VMT PREVIEW",                  // window title
        640,                               // width, in pixels
        480,                               // height, in pixels
        SDL_WINDOW_OPENGL                  // flags - see below
    );

    // Check that the window was successfully created
    if (window == NULL) {
        // In the case that the window could not be made...
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create window: %s\n", SDL_GetError());
        return 1;
    }

    while (!done) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                done = true;
            }
        }

        // Do game logic, present a frame, etc.
    }

    // Close and destroy the window
    SDL_DestroyWindow(window);

    // Clean up
    SDL_Quit();









    uint64_t start = Counter();

    Camera camera;

    //camera.aspectRatio = 13.0 / 9.0;
    //camera.aspectRatio     = 2.34;
    camera.aspectRatio = 1.777;
    camera.imageWidth      = 1280;
    camera.samplesPerPixel = 500;
    camera.maxDepth        = 50;

    camera.vfov = 20;

    camera.lookFrom = vec3(13, 3, 3) * 2;
    camera.lookAt   = vec3(4, 0.0, 1.0);
    camera.vUp      = vec3(0, 1, 0);

    camera.defocusAngle  = 0.6;
    camera.focusDistance = 20.0;

    /////////////////////////////////////////////////

    camera.Render(new RtiowScene());

    //RtiowScene::World().Clear();
    
    uint64_t end  = Counter();
    printf("\nRENDER TIME: %f\n", (end - start) / 1e9);
}
