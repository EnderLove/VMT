#include "scene.h"
#include "camera.h"
#include "clock.h"

#include <SDL3/SDL.h>

#define SCR_ASPECTRATIO 1.777
#define SCR_WIDTH 1280
#define SCR_HEIGHT 720

static inline uint32_t rgba(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) {
    return (static_cast<uint32_t>(r) << 24) |
        (static_cast<uint32_t>(g) << 16) |
        (static_cast<uint32_t>(b) << 8) |
        static_cast<uint32_t>(a);
}

static uint32_t shade_pixel(int x, int y, int width, int height) {
    uint8_t r = static_cast<uint8_t>((255 * x) / (width - 1));
    uint8_t g = static_cast<uint8_t>((255 * y) / (height - 1));
    uint8_t b = 140;
    return rgba(r, g, b);
}


int main(){

    SDL_Window*   window   = nullptr;
    SDL_Renderer* renderer = nullptr;
    bool done = false;

    SDL_Init(SDL_INIT_VIDEO);              

    if (!SDL_CreateWindowAndRenderer("VMT PREVIEW", SCR_WIDTH, SCR_HEIGHT, 0, &window, &renderer)) {
        SDL_Quit();
        return 1;
    }

    SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, SCR_WIDTH, SCR_HEIGHT);

    if (!texture) {
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    ///////////////////////////////////////////////////////////////////////////////////

    std::vector<uint32_t> framebuffer(SCR_WIDTH * SCR_HEIGHT, rgba(0, 0, 0));

    for (int y = 0; y < SCR_HEIGHT; ++y) {
        for (int x = 0; x < SCR_WIDTH; ++x) {
            framebuffer[y * SCR_WIDTH + x] = shade_pixel(x, y, SCR_WIDTH, SCR_HEIGHT);
        }
    }

    uint64_t start = Counter();

    Camera camera;

    //camera.aspectRatio = 13.0 / 9.0;
    //camera.aspectRatio     = 2.34;
    camera.aspectRatio = SCR_ASPECTRATIO;
    camera.imageWidth = SCR_WIDTH;
    camera.samplesPerPixel = 500;
    camera.maxDepth = 50;

    camera.vfov = 20;

    camera.lookFrom = vec3(13, 3, 3) * 2;
    camera.lookAt = vec3(4, 0.0, 1.0);
    camera.vUp = vec3(0, 1, 0);

    camera.defocusAngle = 0.6;
    camera.focusDistance = 20.0;

    /////////////////////////////////////////////////

    camera.Render(new RtiowScene(), framebuffer);

    //RtiowScene::World().Clear();

    uint64_t end = Counter();
    printf("\nRENDER TIME: %f\n", (end - start) / 1e9);

    ////////////////////////////////////////////////////////////////////////////////////

    SDL_UpdateTexture(
        texture,
        nullptr,
        framebuffer.data(),
        SCR_WIDTH * static_cast<int>(sizeof(uint32_t))
    );

    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }

        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, texture, nullptr, nullptr);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}