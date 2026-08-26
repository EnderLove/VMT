#include <memory>

#include "rtgeneral.h"
#include "camera.h"
#include "hittable_list.h"
#include "sphere.h"

int main(){
    HittableList world;
    world.Add(std::make_shared<Sphere>(vec3(0.0, 0.0, -1.2), 0.5));
    world.Add(std::make_shared<Sphere>(vec3(0.0, -100.5, -1.0), 100));
    world.Add(std::make_shared<Sphere>(vec3(1.5, 0.5, -2.0), 1));
    world.Add(std::make_shared<Sphere>(vec3(-1.5, 0.2, -2.0), 0.7));
    world.Add(std::make_shared<Sphere>(vec3(1.0, -0.3, -1.2), 0.2));

    Camera camera;

    camera.aspectRatio = 16.0 / 9.0;
    camera.imageWidth = 400;
    camera.samplesPerPixel = 10;
    camera.maxDepth = 50;

    camera.Render(world);
}
