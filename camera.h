#ifndef CAMERA_H
#define CAMERA_H

#include "hittable.h"
#include "vec3.h"

//const double ASPECT_RATIO = 16.0 / 9.0;
//const int IMG_WIDTH  = 512;

class Camera {
public:
    double aspectRatio = 1.0;
    int imageWidth = 100;

public:
    void Render(const Hittable& world) {
        Initialize();
        std::ofstream ppmFile("out.ppm", std::ios::out);

        ppmFile << "P3\n" << imageWidth << ' ' << imageHeight << "\n255\n";

        for (int j = 0; j < imageHeight; j++){
            std::clog << "\rScanlines remaining: " << (imageHeight - j) << ' ' << std::flush;
            for (int i = 0; i < imageWidth; i++){
                auto pixelCenter = initialVpPixel + (i * pxDelta_u) + (j * pxDelta_v);
                auto rayDirection = pixelCenter - center;
                ray r(center, rayDirection);

                auto pixelColor = RayColor(r, world); 
                writeColor(ppmFile, pixelColor);
            }
        }
        std::clog << "\rDone.                              \n";
    }

private:

    void Initialize() {
        imageHeight = int(imageWidth / aspectRatio);
        imageHeight = (imageHeight < 1) ? 1 : imageHeight;

        center = vec3(0.0, 0.0, 0.0);

        // Viewport dimensions 
        auto focalLenght = 1.0;
        auto viewportHeight = 2.0;
        auto viewportWidth = viewportHeight * (double(imageWidth) / imageHeight);

        auto viewport_u = vec3(viewportWidth, 0.0, 0.0);
        auto viewport_v = vec3(0.0, -viewportHeight, 0.0);

        // Deltas 
        pxDelta_u = viewport_u / imageWidth;
        pxDelta_v = viewport_v / imageHeight;

        auto viewportUpperLeft = center - vec3(0.0, 0.0, focalLenght) - viewport_u / 2 - viewport_v / 2;

        initialVpPixel = viewportUpperLeft + 0.5 * (pxDelta_u + pxDelta_v);
    }

    vec3 RayColor(const ray& ray, const Hittable& world) const {
        HitRecord record;

        if (world.Hit(ray, Interval(0, infinity), record)){
            return 0.5 * (record.normal + vec3(1.0, 1.0, 1.0));
        }

        vec3 unitDirection = unitVec(ray.direction());
        auto a = 0.5 * (unitDirection.Y() + 1.0);
        //return (1.0 - a) * vec3(0.0, 0.0, 0.0) + a * vec3(0.5, 0.7, 1.0);
        return vec3(0.0, 0.0, 0.0); 
    }

private:
    int imageHeight;
    vec3 center;
    vec3 initialVpPixel; // Location of pixel (0, 0)
    vec3 pxDelta_u;
    vec3 pxDelta_v;
};

#endif // CAMERA_H!
