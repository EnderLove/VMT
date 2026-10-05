#include "../include/scene.h"
#include "../include/hittable.h"
#include "../include/color.h"
#include "../include/rtgeneral.h"
#include "../include/vec3.h"
#include "../include/material.h"
#include <string>

#include "../include/camera.h"

void Camera::Render(const Scene* scene) {
    Initialize();
    //std::string filename = "out" + std::to_string(fileIndex) + ".ppm";
    //std::ofstream ppmFile(filename, std::ios::out);
    std::ofstream ppmFile("out.ppm", std::ios::out);

    ppmFile << "P3\n" << imageWidth << ' ' << imageHeight << "\n255\n";

    for (int j = 0; j < imageHeight; j++){
        std::clog << "\rScanlines remaining: " << (imageHeight - j) << ' ' << std::flush;
        for (int i = 0; i < imageWidth; i++){
            vec3 pixelColor(0.0, 0.0, 0.0);

            for (int sample = 0; sample < samplesPerPixel; sample++){
                ray r = GetRay(i, j);
                pixelColor += RayColor(r, maxDepth, scene->world());
            } 
            writeColor(ppmFile, pixelSamplesScale * pixelColor);
        }
    }
    std::clog << "\rDone.                              \n";
}


void Camera::Initialize() {
    imageHeight = int(imageWidth / aspectRatio);
    imageHeight = (imageHeight < 1) ? 1 : imageHeight;

    pixelSamplesScale = 1.0 / samplesPerPixel;

    center = lookFrom;

    // Viewport dimensions 
    //auto focalLenght = (lookFrom - lookAt).Length();
    auto theta = DegreesToRadians(vfov);
    auto h = std::tan(theta / 2);
    //auto viewportHeight = 2.0 * h * focalLenght;
    auto viewportHeight = 2.0 * h * focusDistance;
    auto viewportWidth = viewportHeight * (double(imageWidth) / imageHeight);

    w = unitVec(lookFrom - lookAt);
    u = unitVec(cross(vUp, w));
    v = cross(w, u);

    auto viewport_u = viewportWidth * u; 
    auto viewport_v = viewportHeight * -v; 

    // Deltas 
    pxDelta_u = viewport_u / imageWidth;
    pxDelta_v = viewport_v / imageHeight;

    //auto viewportUpperLeft = center - (focalLenght * w) - viewport_u / 2 - viewport_v / 2;
    auto viewportUpperLeft = center - (focusDistance * w) - viewport_u / 2 - viewport_v / 2;

    initialVpPixel = viewportUpperLeft + 0.5 * (pxDelta_u + pxDelta_v);

    auto defocusRadius = focusDistance * std::tan(DegreesToRadians(defocusAngle / 2));
    defocusDisk_u = u * defocusRadius;
    defocusDisk_v = v * defocusRadius;
}

ray Camera::GetRay(int i, int j) const {
    auto offset = SampleSquare();
    auto pixelSample = initialVpPixel + ((i + offset.X()) * pxDelta_u) + ((j + offset.Y()) * pxDelta_v);

    auto rayOrigin = (defocusAngle <= 0) ? center : DefocusDiskSample();
    auto rayDirection = pixelSample - rayOrigin;
    auto rayTime = RandomDouble(0, 1.0);

    return ray(rayOrigin, rayDirection, rayTime);
}

vec3 Camera::SampleSquare() const {
    return vec3(RandomDouble() - 0.5, RandomDouble() - 0.5, 0.0);
}

vec3 Camera::DefocusDiskSample() const {
    vec3 p = RandomInUnitDisk();
    return center + (p[0] * defocusDisk_u) + (p[1] * defocusDisk_v);
}

vec3 Camera::RayColor(const ray& r, int depth, const Hittable* world) const {
    if (depth <= 0) return vec3(0.0, 0.0, 0.0);

    HitRecord record;

    if (world->Hit(r, Interval(0.001, infinity), record)){
        ray scattered;
        color attenuation;
        color emmited;

        emmited = record.material->Emmited();
        if (record.material->Scatter(r, record, attenuation, scattered))
            return emmited + attenuation * RayColor(scattered, depth - 1, world);
        else 
            return emmited;
        //return vec3(0.0, 0.0, 0.0);
    }

    return vec3(0.01, 0.01, 0.015) * 0.4;

    vec3 unitDirection = unitVec(r.direction());
    auto a = 0.5 * (unitDirection.Y() + 1.0);
    return (1.0 - a) * vec3(0.014, 0.015, 0.031) + a * vec3(0.1, 0.036, 0.005);
    //return (1.0 - a) * vec3(0.8, 0.8, 1.0) + a * vec3(0.7, 0.2, 0.5);
    //return vec3(0.0, 0.0, 0.0); 
}
