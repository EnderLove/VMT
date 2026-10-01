#include <cstdint>
#include <memory>

#include "scene.h"
#include "rtgeneral.h"
#include "camera.h"
#include "hittable_list.h"
#include "sphere.h"
#include "material.h"

#define DEG_TO_RAD(x) x * 0.01745329252

static uint64_t Counter() {
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    return (uint64_t) now.tv_sec * UINT64_C(1000000000) + (uint64_t) now.tv_nsec;
}

int main(){
    uint64_t start = Counter();

    Camera camera;

    camera.aspectRatio = 9.0 / 16.0;
    camera.imageWidth = 1600;
    camera.samplesPerPixel = 100;
    camera.maxDepth = 50;

    camera.vfov = 20;

    float x = 1.5;
    float y = -0.2;
    float z = 1.0;

    x = 0;
    y = 0.5;
    z = 3.0;

    float angle = 0;

    float xr = x * cos(angle) + z * sin(angle);
    float yr = y;
    float zr = x * -sin(angle) + z * cos(angle);

    //camera.lookFrom = vec3(x, y, z);
    camera.lookFrom = vec3(13, 3, 3) * 2;
    camera.lookAt   = vec3(4, 0.0, 1.0);
    camera.vUp      = vec3(0, 1, 0);

    camera.defocusAngle = 0.1;
    camera.focusDistance = 10.0;

    /////////////////////////////////////////////////
    camera.Render(new BallScene());

    //printf("FRAME %2d DONE\n", i);
    printf("VEC3[%2f %2f %2f]", xr, yr, zr);

    //RtiowScene::World().Clear();
    
    uint64_t end  = Counter();
    printf("\nTIME: %f\n", (end - start) / 1e9);
}
