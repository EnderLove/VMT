#include <iostream>
#include <fstream>

#include "ray.h" // Order of includes
#include "vec3.h"
#include "color.h"

const double ASPECT_RATIO = 16.0 / 9.0;
const int IMG_WIDTH  = 512;

double hitSphere(const vec3& center, double radius, const ray& ray) {
    vec3 oc = center - ray.origin();
    auto a = dot(ray.direction(), ray.direction());
    auto b = -2.0 * dot(ray.direction(), oc);
    auto c = dot(oc, oc) - radius * radius;
    auto discriminant = b * b - 4 * a * c;

    if (discriminant < 0) return -1.0;
    else return (-b - std::sqrt(discriminant)) / (2.0 * a);
}

vec3 rayColor(const ray& r) { 
    auto t = hitSphere(vec3(0.0, 0.0, -1.0), 0.5, r);

    if (t > 0.0) {
        vec3 N = unitVec(r.pointAt(t) - vec3(0.0, 0.0, -1.0));
        return 0.5 * vec3(N.X() + 1, N.Y() + 1, N.Z() + 1);
    }

    vec3 unitDirection = unitVec(r.direction());
    auto a = 0.5 * (unitDirection.Y() + 1.0);

    return (1.0 - a) * vec3(1.0, 1.0, 1.0) + a * vec3(0.5, 0.7, 1.0); // LERP 
}

int main(){
    // Image 
    int imageHeight = int(IMG_WIDTH / ASPECT_RATIO); // Cast to int because images have int dimensions
    imageHeight = (imageHeight < 1) ? 1 : imageHeight; // Just to verify that is at least one :p

    // The viewport has real numbers so we do not care about integers this is just a virtual thing
    //Camera
    double focalLength = 1.0;
    double viewportHeight = 2.0;
    double viewportWidth  = viewportHeight * (double(IMG_WIDTH) / imageHeight); // We don't use ASPECT_RATIO because of the int nature of the image dimensions
    vec3 cameraCenter = vec3(0.0f, 0.0f, 0.0f);

    vec3 viewport_u = vec3(viewportWidth, 0.0f, 0.0f);
    vec3 viewport_v = vec3(0.0f, -viewportHeight, 0.0f);

    vec3 pxDelta_u = viewport_u / IMG_WIDTH;
    vec3 pxDelta_v = viewport_v / imageHeight;

    vec3 viewportUpperLeft = cameraCenter - vec3(0.0f, 0.0f, focalLength) - viewport_u / 2 - viewport_v / 2;

    vec3 initalVpPixel = viewportUpperLeft + 0.5 * (pxDelta_u + pxDelta_v);

    // Render Proccess 
    std::ofstream ppmFile("out.ppm", std::ios::out);

    ppmFile << "P3\n" << IMG_WIDTH << ' ' << imageHeight << "\n255\n";

    for (int j = 0; j < imageHeight; j++){
        std::clog << "\rScanlines remaining: " << (imageHeight - j) << ' ' << std::flush;
        for (int i = 0; i < IMG_WIDTH; i++){
            auto pixelCenter = initalVpPixel + (i * pxDelta_u) + (j * pxDelta_v);
            auto rayDirection = pixelCenter - cameraCenter;
            ray r(cameraCenter, rayDirection);

            auto pixelColor = rayColor(r); 
            writeColor(ppmFile, pixelColor);
        }
    }
    std::clog << "\rDone.                              \n";
}
