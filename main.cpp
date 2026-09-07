#include <memory>

#include "rtgeneral.h"
#include "camera.h"
#include "hittable_list.h"
#include "sphere.h"
#include "material.h"

int main(){
    HittableList world;

        auto matLamber01 = std::make_shared<Lambertian>(vec3(0.8, 0.4, 0.0));
        auto matLamber02 = std::make_shared<Lambertian>(vec3(0.1, 0.2, 0.5));
        auto matMetal01 = std::make_shared<Metal>(vec3(0.8, 0.3, 0.2), 1.0);
        auto matMetal02 = std::make_shared<Metal>(vec3(0.8, 0.6, 0.2), 0.15);
        auto matMetal03 = std::make_shared<Metal>(vec3(0.7, 0.7, 0.7), 0.0);

    double bubblePosIncrement = 7.0 / 120.0;
    double bubblePos = -3.5;
   
    for (int i = 0; i < 120; i++){
        //printf("%f", 1.0 + double(i / 20.0));
        //auto matGlass = std::make_shared<Dielectric>(3.95 + double(i / 20.0)); 
        auto matGlass = std::make_shared<Dielectric>(1.0 / 1.33); 

        bubblePos += (double)bubblePosIncrement;

        //world.Add(std::make_shared<Sphere>(vec3(0.0, 0.0, -1.2), 0.5, matLamber02)); // Center sphere
        //world.Add(std::make_shared<Sphere>(vec3(0.0, -100.5, -1.0), 100, matLamber01));
        world.Add(std::make_shared<Sphere>(vec3(0.0, -100.5, -1.0), 100, matMetal01)); // Floor
        world.Add(std::make_shared<Sphere>(vec3(1.5, 0.5, -2.0), 1, matMetal03)); // Back right 
        world.Add(std::make_shared<Sphere>(vec3(-1.5, 0.2, -2.0), 0.7, matMetal02)); // left sphere
        //world.Add(std::make_shared<Sphere>(vec3(-1.5, 5.0, -5.0), 5.0, matMetal03));
        world.Add(std::make_shared<Sphere>(vec3(1.0, -0.3, -1.2), 0.2, matMetal03)); // front right
        world.Add(std::make_shared<Sphere>(vec3(bubblePos, 0.0, -1.2), 0.5, matGlass)); // Center sphere
        
        Camera camera;

        camera.aspectRatio = 16.0 / 9.0;
        camera.imageWidth = 1600;
        camera.samplesPerPixel = 1;
        camera.maxDepth = 50;

        camera.Render(world, i);

        printf("FRAME %2d DONE\n", i);

        world.Clear();
    }
}
