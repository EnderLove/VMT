#include <SDL3/SDL.h>
#include <thread>

#include "scene.h"
#include "camera.h"
#include "clock.h"

const float SCR_ASPECTRATIO = 1.777;
const int SCR_WIDTH = 2560;
const int SCR_HEIGHT = SCR_WIDTH / SCR_ASPECTRATIO;

static uint32_t shade_pixel(int x, int y, int width, int height) {
    uint8_t r = static_cast<uint8_t>((255 * x) / (width  - 1));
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
   
    std::vector<uint32_t> framebuffer(SCR_WIDTH * int(SCR_WIDTH / SCR_ASPECTRATIO), rgba(0, 0, 0));

    ///////////////////////////////////////////////////////////////////////////////////

    Camera camera;

    //camera.aspectRatio = 13.0 / 9.0;
    //camera.aspectRatio     = 2.34;
    camera.aspectRatio = SCR_ASPECTRATIO;
    camera.imageWidth = SCR_WIDTH;
    camera.samplesPerPixel = 50;
    camera.maxDepth = 50;

    camera.vfov = 20;

    camera.lookFrom = vec3(13, 3, 3) * 2;
    camera.lookAt = vec3(4, 0.0, 1.0);
    camera.vUp = vec3(0, 1, 0);

    camera.defocusAngle = 0.6;
    camera.focusDistance = 20.0;

    Scene* scene = new RtiowScene();

    uint16_t numThreads = std::thread::hardware_concurrency();
    if (numThreads == 0) numThreads = 4;

    std::atomic<int> completedWorkers = 0;
    std::vector<std::thread> workers;
    workers.reserve(numThreads);

    uint64_t start = Counter();


    int baseRows  = static_cast<int>(SCR_WIDTH / SCR_ASPECTRATIO) / static_cast<int>(numThreads);
    int extraRows = static_cast<int>(SCR_WIDTH / SCR_ASPECTRATIO) % static_cast<int>(numThreads);
    int currentRow = 0;
    
    printf("NumThreads: %d\nBaseRows: % d\nExtraRows %d\nImageH: %d\n", numThreads, baseRows, extraRows, camera.getImgHeight());

    for (unsigned int t = 0; t < numThreads; t++) {
        int rowForThreads = baseRows + (static_cast<int>(t) < extraRows ? 1 : 0);
        int startRow = currentRow;
        int endRow = startRow + rowForThreads;
        currentRow = endRow;
    
        workers.emplace_back([&, startRow, endRow]() {
            camera.Render(scene, std::ref(framebuffer), startRow, endRow);
            completedWorkers.fetch_add(1, std::memory_order_release);
        });
    }

    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
            if (event.key.key == SDLK_ESCAPE) {
                running = false;
            }
        }

        SDL_UpdateTexture(
            texture,
            nullptr,
            framebuffer.data(),
            SCR_WIDTH * static_cast<int>(sizeof(uint32_t))
        );

        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, texture, nullptr, nullptr);
        SDL_RenderPresent(renderer);
    }

    for (auto& worker : workers) {
        if (worker.joinable()) worker.join();
    }

    //RtiowScene::World().Clear();

    uint64_t end = Counter();
    printf("\nRENDER TIME: %f\n", (end - start) / 1e9);

    ////////////////////////////////////////////////////////////////////////////////////

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}