#include <memory>

#include "rtgeneral.h"
#include "camera.h"
#include "hittable_list.h"
#include "sphere.h"

int main(){
    HittableList world;
    world.Add(std::make_shared<Sphere>(vec3(0.0, 0.05, -1.2), 0.5));
    world.Add(std::make_shared<Sphere>(vec3(0.0, -100.5, -1.0), 100));
    world.Add(std::make_shared<Sphere>(vec3(1.5, -1.0, -2.0), 1));
    world.Add(std::make_shared<Sphere>(vec3(-1.5, -0.6, -2.0), 1));
    world.Add(std::make_shared<Sphere>(vec3(1.5, 1.6, -4.0), 1));

    Camera camera;

    camera.aspectRatio = 16.0 / 9.0;
    camera.imageWidth = 400;
    camera.samplesPerPixel = 100;
    camera.maxDepth = 50;

    camera.Render(world);
}
