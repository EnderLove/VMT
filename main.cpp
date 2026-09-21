#include <cstdint>
#include <memory>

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
    HittableList world;

        auto matLamber01 = std::make_shared<Lambertian>(vec3(0.9, 0.8, 0.9));
        auto matLamber02 = std::make_shared<Lambertian>(vec3(0.3, 0.3, 0.3));
        auto matMetal01 = std::make_shared<Metal>(vec3(0.5, 0.5, 0.5), 1.0);
        auto matMetal02 = std::make_shared<Metal>(vec3(0.7, 0.7, 0.9), 0.05);
        auto matMetal03 = std::make_shared<Metal>(vec3(0.7, 0.7, 0.7), 0.0);
        auto diffLight = std::make_shared<DiffuseLight>();
    
        auto matBubble = std::make_shared<Dielectric>(vec3(1.0, 0.7, 0.7), 1.0 / 1.50); 
        auto matAirGreen = std::make_shared<Dielectric>(vec3(0.7, 1.0, 0.7), 1.50); 
        auto matAirBlue  = std::make_shared<Dielectric>(vec3(0.7, 0.7, 1.0), 1.50); 
        auto matAirRed   = std::make_shared<Dielectric>(vec3(1.0, 0.7, 0.7), 1.50); 
        auto matAirPink  = std::make_shared<Dielectric>(vec3(1.0, 0.7, 1.0), 1.50); 
        
        auto air = std::make_shared<Dielectric>(vec3(1.0, 1.0, 1.0), 1.0); 


    double bubblePosIncrement = 1.4 / 120.0;
    double bubblePos = -0.4;
   
    uint64_t start = Counter();

    //for (int i = 0; i < 120; i++){
        //printf("%f", 1.0 + double(i / 20.0));

    /*
        world.Add(std::make_shared<Sphere>(vec3(0.0, -100.5, -1.0), 100, matLamber01)); // Floor
        world.Add(std::make_shared<Sphere>(vec3(-8, 8, 0.0), 5, diffLight)); // Big sun 
      
        float bubbleSize = 0.3;
        world.Add(std::make_shared<Sphere>(vec3( 1.0, -0.2,  0.0), bubbleSize, matAirGreen)); // Floor
        world.Add(std::make_shared<Sphere>(vec3(-1.0, -0.2,  0.0), bubbleSize, matAirBlue)); // Floor
        world.Add(std::make_shared<Sphere>(vec3( 0.0, -0.2,  1.0), bubbleSize, matAirRed)); // Floor
        world.Add(std::make_shared<Sphere>(vec3( 0.0, -0.2, -1.0), bubbleSize, matAirPink)); // Floor
         
        world.Add(std::make_shared<Sphere>(vec3(-1.5, 1.8, -3.0), 2, matMetal03)); // Back right 
        world.Add(std::make_shared<Sphere>(vec3(-3.9, -1.0, 1.5), 2, matMetal02)); // Back right 
    */

        //world.Add(std::make_shared<Sphere>(vec3(0.0, 3, -7.0), 5, diffLight)); // Sun
        world.Add(std::make_shared<Sphere>(vec3(0.0, -100.0, 0.0), 100, matLamber01)); // Floor
        
        //world.Add(std::make_shared<Sphere>(vec3( 402.5, 0.0, 0.0), 400, matLamber02)); // Floor
        //world.Add(std::make_shared<Sphere>(vec3(-402.5, 0.0, 0.0), 400, matLamber02)); // Floor
                                                                                            
        world.Add(std::make_shared<Sphere>(vec3(1.5, 1.0, 0.0), 1, matAirPink)); // sphere
        world.Add(std::make_shared<Sphere>(vec3(1.5, 1.0, 0.0), 0.90, air)); // sphere

        world.Add(std::make_shared<Sphere>(vec3(0.0, 0.3, 1.4), 0.3, matAirRed)); // sphere
        world.Add(std::make_shared<Sphere>(vec3(0.0, 0.3, 1.4), 0.29, air)); // sphere
        


        Camera camera;

        camera.aspectRatio = 16.0 / 9.0;
        camera.imageWidth = 400;
        camera.samplesPerPixel = 100;
        camera.maxDepth = 50;

        camera.vfov = 65;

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

        camera.lookFrom = vec3(x, y, z);
        camera.lookAt = vec3(0, 0.0, 0.0);
        camera.vUp = vec3(0, 1, 0);

        camera.defocusAngle = 10.0;
        camera.focusDistance = 1.4;

        /////////////////////////////////////////////////
        camera.Render(world);

        //printf("FRAME %2d DONE\n", i);
        printf("VEC3[%2f %2f %2f]", xr, yr, zr);

        world.Clear();
    //}
    
    uint64_t end  = Counter();
    printf("\nTIME: %f\n", (end - start) / 1e9);
}
