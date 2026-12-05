#ifndef CAMERA_H
#define CAMERA_H

#include "scene.h"
#include "hittable.h"
#include "color.h"
#include "rtgeneral.h"
#include "vec3.h"
#include "material.h"
#include <string>

class Camera {
public:
    double aspectRatio = 1.0;
    int imageWidth = 100;
    int samplesPerPixel = 10; // This the count the random samples for each pixel 
    int maxDepth = 10; // Number of maximun ray bounces 

    double vfov = 90.0;
    vec3 lookFrom = vec3(0.0, 0.0, 0.0);
    vec3 lookAt   = vec3(0.0, 0.0, -1.0);
    vec3 vUp      = vec3(0.0, 1.0, 0.0);

    double defocusAngle = 0;
    double focusDistance = 10;

public:
    void Render(const Scene* scene, std::vector<uint32_t> &framebuffer);
    void Render(const Scene* scene, std::vector<uint32_t>& framebuffer, int startRow, int endRow);

    int getImgHeight() const;

private:
    void Initialize();

    ray GetRay(int i, int j) const;

    vec3 SampleSquare() const;

    vec3 DefocusDiskSample() const;

    vec3 RayColor(const ray& r, int depth, const Hittable* world) const;

private:
    int imageHeight;
    double pixelSamplesScale;
    vec3 center;
    vec3 initialVpPixel; // Location of pixel (0, 0)
    vec3 pxDelta_u;
    vec3 pxDelta_v;

    vec3 u, v, w; // frame basis vectors
                
    vec3 defocusDisk_u;
    vec3 defocusDisk_v;
};

#endif // CAMERA_H!
