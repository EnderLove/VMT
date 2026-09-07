#ifndef CAMERA_H
#define CAMERA_H

#include "hittable.h"
#include "color.h"
#include "rtgeneral.h"
#include "vec3.h"
#include "material.h"
#include <string>

//const double ASPECT_RATIO = 16.0 / 9.0;
//const int IMG_WIDTH  = 512;

class Camera {
public:
    double aspectRatio = 1.0;
    int imageWidth = 100;
    int samplesPerPixel = 10; // This the count the random samples for each pixel 
    int maxDepth = 10; // Number of maximun ray bounces 

public:
    void Render(const Hittable& world, int fileIndex) {
        Initialize();
        std::string filename = "out" + std::to_string(fileIndex) + ".ppm";
        std::ofstream ppmFile(filename, std::ios::out);
        //std::ofstream ppmFile("out.ppm", std::ios::out);

        ppmFile << "P3\n" << imageWidth << ' ' << imageHeight << "\n255\n";

        for (int j = 0; j < imageHeight; j++){
            std::clog << "\rScanlines remaining: " << (imageHeight - j) << ' ' << std::flush;
            for (int i = 0; i < imageWidth; i++){
                vec3 pixelColor(0.0, 0.0, 0.0);

                for (int sample = 0; sample < samplesPerPixel; sample++){
                    ray r = GetRay(i, j);
                    pixelColor += RayColor(r, maxDepth, world);
                } 
                writeColor(ppmFile, pixelSamplesScale * pixelColor);
            }
        }
        std::clog << "\rDone.                              \n";
    }

private:

    void Initialize() {
        imageHeight = int(imageWidth / aspectRatio);
        imageHeight = (imageHeight < 1) ? 1 : imageHeight;

        pixelSamplesScale = 1.0 / samplesPerPixel;

        center = vec3(0.0, 0.0, 0.0);

        // Viewport dimensions 
        auto focalLenght = 1.0;
        auto viewportHeight = 2.0;
        auto viewportWidth = viewportHeight * (double(imageWidth) / imageHeight);
        
        //viewportWidth = 2.0;
        //viewportHeight = viewportWidth / (double(imageWidth) / imageHeight); // Inversing the fov 

        auto viewport_u = vec3(viewportWidth, 0.0, 0.0);
        auto viewport_v = vec3(0.0, -viewportHeight, 0.0);

        // Deltas 
        pxDelta_u = viewport_u / imageWidth;
        pxDelta_v = viewport_v / imageHeight;

        auto viewportUpperLeft = center - vec3(0.0, 0.0, focalLenght) - viewport_u / 2 - viewport_v / 2;

        initialVpPixel = viewportUpperLeft + 0.5 * (pxDelta_u + pxDelta_v);
    }

    ray GetRay(int i, int j) const {
        auto offset = SampleSquare();
        auto pixelSample = initialVpPixel + ((i + offset.X()) * pxDelta_u) + ((j + offset.Y()) * pxDelta_v);

        auto rayOrigin = center;
        auto rayDirection = pixelSample - rayOrigin;

        return ray(rayOrigin, rayDirection);
    }

    vec3 SampleSquare() const {
        return vec3(RandomDouble() - 0.5, RandomDouble() - 0.5, 0.0);
    }

    vec3 RayColor(const ray& r, int depth, const Hittable& world) const {
        if (depth <= 0) return vec3(0.0, 0.0, 0.0);

        HitRecord record;

        if (world.Hit(r, Interval(0.001, infinity), record)){
            ray scattered;
            color attenuation;

            if (record.material->Scatter(r, record, attenuation, scattered))
                return attenuation * RayColor(scattered, depth - 1, world);
            return vec3(0.0, 0.0, 0.0);
        }

        vec3 unitDirection = unitVec(r.direction());
        auto a = 0.5 * (unitDirection.Y() + 1.0);
        return (1.0 - a) * vec3(1.0, 1.0, 1.0) + a * vec3(0.2, 0.4, 1.0);
        //return (1.0 - a) * vec3(0.8, 0.8, 1.0) + a * vec3(0.7, 0.2, 0.5);
        //return vec3(0.0, 0.0, 0.0); 
    }

private:
    int imageHeight;
    double pixelSamplesScale;
    vec3 center;
    vec3 initialVpPixel; // Location of pixel (0, 0)
    vec3 pxDelta_u;
    vec3 pxDelta_v;
};

#endif // CAMERA_H!
