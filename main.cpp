#include <memory>

#include "rtgeneral.h"
#include "camera.h"
#include "hittable_list.h"
#include "sphere.h"
#include "material.h"

int main(){
    HittableList world;

    auto matLamber01 = std::make_shared<Lambertian>(vec3(0.8, 0.8, 0.0));
    auto matLamber02 = std::make_shared<Lambertian>(vec3(0.1, 0.2, 0.5));
    auto matMetal01 = std::make_shared<Metal>(vec3(0.8, 0.8, 0.8));
    auto matMetal02= std::make_shared<Metal>(vec3(0.8, 0.6, 0.2));

    auto temp = new Metal(vec3(0.0, 0.0, 0.0));

    world.Add(std::make_shared<Sphere>(vec3(0.0, 0.0, -1.2), 0.5, matLamber02));
    world.Add(std::make_shared<Sphere>(vec3(0.0, -100.5, -1.0), 100, matLamber01));
    world.Add(std::make_shared<Sphere>(vec3(1.5, 0.5, -2.0), 1, matMetal01));
    world.Add(std::make_shared<Sphere>(vec3(-1.5, 0.2, -2.0), 0.7, matMetal02));
    world.Add(std::make_shared<Sphere>(vec3(1.0, -0.3, -1.2), 0.2, matMetal01));

    Camera camera;

    camera.aspectRatio = 16.0 / 9.0;
    camera.imageWidth = 400;
    camera.samplesPerPixel = 100;
    camera.maxDepth = 50;

    camera.Render(world);
}
