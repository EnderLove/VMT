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

    /*
    HittableList world;
    
    auto ground_material = std::make_shared<Lambertian>(color(0.5, 0.5, 0.5));
    world.Add(std::make_shared<Sphere>(point3(0,-1000,0), 1000, ground_material));

    for (int a = -11; a < 11; a++) {
        for (int b = -11; b < 11; b++) {
            auto choose_mat = RandomDouble();
            point3 center(a + 0.9 * RandomDouble(), 0.2, b + 0.9 * RandomDouble());

            if ((center - point3(4, 0.2, 0)).Length() > 0.9) {
                std::shared_ptr<Material> sphere_material;

                if (choose_mat < 0.8) {
                    // diffuse
                    auto albedo = color::random() * color::random();
                    sphere_material = std::make_shared<Lambertian>(albedo);
                    world.Add(std::make_shared<Sphere>(center, 0.2, sphere_material));
                } else if (choose_mat < 0.95) {
                    // metal
                    auto albedo = color::random(0.5, 1);
                    auto fuzz = RandomDouble(0, 0.5);
                    sphere_material = std::make_shared<Metal>(albedo, fuzz);
                    world.Add(std::make_shared<Sphere>(center, 0.2, sphere_material));
                } else {
                    // glass
                    sphere_material = std::make_shared<Dielectric>(vec3(1.0, 1.0, 1.0), 1.5);
                    world.Add(std::make_shared<Sphere>(center, 0.2, sphere_material));
                }
            }
        }
    }

    auto material1 = std::make_shared<Dielectric>(vec3(1.0, 1.0, 1.0), 1.5);
    world.Add(std::make_shared<Sphere>(point3(0, 1, 0), 1.0, material1));

    auto material2 = std::make_shared<Lambertian>(color(0.4, 0.2, 0.1));
    world.Add(std::make_shared<Sphere>(point3(-4, 1, 0), 1.0, material2));

    auto material3 = std::make_shared<Metal>(color(0.7, 0.6, 0.5), 0.0);
    world.Add(std::make_shared<Sphere>(point3(4, 1, 0), 1.0, material3));
    */

    Camera camera;

    camera.aspectRatio = 16.0 / 9.0;
    camera.imageWidth = 400;
    camera.samplesPerPixel = 10;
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
    camera.lookFrom = vec3(13, 2, 3);
    camera.lookAt = vec3(0, 0.0, 0.0);
    camera.vUp = vec3(0, 1, 0);

    camera.defocusAngle = 0.6;
    camera.focusDistance = 10.0;

    /////////////////////////////////////////////////
    camera.Render(new RtiowScene());

    //printf("FRAME %2d DONE\n", i);
    printf("VEC3[%2f %2f %2f]", xr, yr, zr);

    //RtiowScene::World().Clear();
    
    uint64_t end  = Counter();
    printf("\nTIME: %f\n", (end - start) / 1e9);
}
