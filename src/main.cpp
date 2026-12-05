#include "scene.h"
#include "camera.h"
#include "clock.h"

int main(){
    uint64_t start = Counter();

    Camera camera;

    //camera.aspectRatio = 13.0 / 9.0;
    //camera.aspectRatio     = 2.34;
    camera.aspectRatio = 1.777;
    camera.imageWidth      = 1280;
    camera.samplesPerPixel = 500;
    camera.maxDepth        = 50;

    camera.vfov = 20;

    camera.lookFrom = vec3(13, 3, 3) * 2;
    camera.lookAt   = vec3(4, 0.0, 1.0);
    camera.vUp      = vec3(0, 1, 0);

    camera.defocusAngle  = 0.6;
    camera.focusDistance = 20.0;

    /////////////////////////////////////////////////

    camera.Render(new RtiowScene());

    //RtiowScene::World().Clear();
    
    uint64_t end  = Counter();
    printf("\nRENDER TIME: %f\n", (end - start) / 1e9);
}
