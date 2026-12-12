#include "scene.h"
#include "bvh.h"
#include "clock.h"

RtiowScene::RtiowScene() {
    auto ground_material = std::make_shared<Lambertian>(color(0.5, 0.5, 0.5));
    auto material1       = std::make_shared<Dielectric>(vec3(1.0, 1.0, 1.0), 1.5);
    auto material2       = std::make_shared<Lambertian>(color(0.4, 0.2, 0.1));
    auto material3       = std::make_shared<Metal>(color(0.7, 0.6, 0.5), 0.0);

    auto checker = std::make_shared<CheckerTexture>(1.0, color(0.0, 0.0, 0.0), color(1.0, 1.0, 1.0));

    auto light  = std::make_shared<DiffuseLight>(vec3(1.0, 1.0, 1.0));

    world_->Add(std::make_shared<Sphere>(vec3(0,-1000,0), 1000, std::make_shared<Lambertian>(checker)));

    for (int a = -6; a < 6; a++) {
        for (int b = -6; b < 6; b++) {
            auto choose_mat = RandomDouble();
            vec3 center(a + 0.9 * RandomDouble(), 0.2, b + 0.9 * RandomDouble());

            if ((center - vec3(4, 0.2, 0)).Length() > 0.9) {
                std::shared_ptr<Material> sphere_material;

                if (choose_mat < 0.8) {
                    // diffuse
                    auto albedo = color::random() * color::random();
                    sphere_material = std::make_shared<Lambertian>(albedo);
                    world_->Add(std::make_shared<Sphere>(center, 0.2, sphere_material));
                } else if (choose_mat < 0.95) {
                    // metal
                    auto albedo = color::random(0.5, 1);
                    auto fuzz = RandomDouble(0, 0.5);
                    sphere_material = std::make_shared<Metal>(albedo, fuzz);
                    world_->Add(std::make_shared<Sphere>(center, 0.2, sphere_material));
                } else {
                    // glass
                    sphere_material = std::make_shared<Dielectric>(vec3(1.0, 1.0, 1.0), 1.5);
                    world_->Add(std::make_shared<Sphere>(center, 0.2, sphere_material));
                }
            }
        }
    }

    world_->Add(std::make_shared<Sphere>(vec3(0, 1, 0), 1.0, material1));
    world_->Add(std::make_shared<Sphere>(vec3(-4, 1, 0), 1.0, material2));
    world_->Add(std::make_shared<Sphere>(vec3(4, 1, 0), 1.0, material3));
    
    world_->Add(std::make_shared<Sphere>(vec3(0, 10, 0), 6.0, light));
    
    printf("WITHOUT BVH:\n");
    uint64_t start = Counter();
    *world_ = HittableList(std::make_shared<BVHNode>(*world_));
    uint64_t end = Counter();
    printf("\nBVH BUILD TIME: %f\n", (end - start) / 1e9);
}

TestScene::TestScene() {
    auto ground_material = std::make_shared<Lambertian>(color(0.9, 0.9, 0.9));
    auto material1       = std::make_shared<Dielectric>(vec3(1.0, 1.0, 1.0), 1.5);
    auto material2       = std::make_shared<Lambertian>(color(0.4, 0.2, 0.1));
    auto material3       = std::make_shared<Metal>(color(0.7, 0.6, 0.5), 0.0);

    auto checker = std::make_shared<CheckerTexture>(1.0, color(0.0, 0.0, 0.0), color(0.9, 0.9, 0.9));

    auto light = std::make_shared<DiffuseLight>(vec3(1.0f, 1.0f, 1.0f));

    auto materialBlue   = std::make_shared<Lambertian>(color(0.0, 0.0, 1.0));
    auto materialRed    = std::make_shared<Lambertian>(color(1.0, 1.0, 0.0));
    auto materialGreen  = std::make_shared<Lambertian>(color(0.0, 1.0, 0.0));
    auto materialViolet = std::make_shared<Lambertian>(color(1.0, 0.0, 1.0));
    auto materialYellow = std::make_shared<Lambertian>(color(1.0, 1.0, 0.0));
    
    world_->Add(std::make_shared<Sphere>(vec3(0,-1000,0), 1000, std::make_shared<Lambertian>(checker)));
    world_->Add(std::make_shared<Sphere>(vec3(0,20,-10), 15, light));

    world_->Add(std::make_shared<Sphere>(vec3(4, 1, 0), 1.0, material1));
    world_->Add(std::make_shared<Sphere>(vec3(0, 1, 0), 1.0, materialBlue));
    world_->Add(std::make_shared<Sphere>(vec3(-4, 1, 0), 1.0, materialGreen));
    world_->Add(std::make_shared<Sphere>(vec3(-8, 1, 0), 1.0, materialYellow));
    world_->Add(std::make_shared<Sphere>(vec3(8, 1, 0), 1.0, materialYellow));
    world_->Add(std::make_shared<Sphere>(vec3(-12, 1, 0), 1.0, materialViolet));
    world_->Add(std::make_shared<Sphere>(vec3(-16, 1, 0), 1.0, materialRed));

    *world_ = HittableList(std::make_shared<BVHNode>(*world_));
}

CheckeredSpheresScene::CheckeredSpheresScene() {

    auto checker = std::make_shared<CheckerTexture>(0.32, color(.2, .3, .1), color(.9, .9, .9));

    world_->Add(std::make_shared<Sphere>(vec3(0, -10, 0), 10, std::make_shared<Lambertian>(checker)));
    world_->Add(std::make_shared<Sphere>(vec3(0, 10, 0), 10 , std::make_shared<Lambertian>(checker)));
}

/*
    camera.lookFrom = vec3(13, 3, 3) * 2;
    camera.lookAt   = vec3(4, 0.0, 1.0);
    camera.vUp      = vec3(0, 1, 0);

    camera.defocusAngle = 0.1;
    camera.focusDistance = 10.0;
*/

PoolScene::PoolScene() {
    auto ground_material = std::make_shared<Lambertian>(color(0.0, 0.50, 0.37));
    auto material2       = std::make_shared<Lambertian>(color(0.4, 0.2, 0.1));

    auto light = std::make_shared<DiffuseLight>(vec3(0.9, 0.9, 0.8));

    //auto materialWhite  = new Resin(color(0.9, 0.9, 0.9));
    auto materialWhite  = std::make_shared<Resin>(color(1.0, 1.0, 1.0));
    auto materialBlack  = std::make_shared<Resin>(color(0.0, 0.0, 0.0));
    auto materialYellow = std::make_shared<Resin>(color(0.9, 0.9, 0.0));
    auto materialRed    = std::make_shared<Resin>(color(0.9, 0.0, 0.0));
    auto materialBlue   = std::make_shared<Resin>(color(0.0, 0.0, 0.9));
    
    world_->Add(std::make_shared<Sphere>(vec3(0,-1000,0), 1000, ground_material));
    world_->Add(std::make_shared<Sphere>(vec3(0,20,-10), 14, light));

    world_->Add(std::make_shared<Sphere>(vec3(2, 1, -1), 1.0, materialBlack));
    world_->Add(std::make_shared<Sphere>(vec3(-7, 1, -3), 1.0, materialRed));
    world_->Add(std::make_shared<Sphere>(vec3(11, 1, 4.5), 1.0, materialBlue));

    vec3 yCenter1 = vec3(6, 1, 1);
    vec3 wCenter1 = vec3(4, 1, 1.5);
    vec3 wCenter2 = vec3(8, 1, 4.0);

    vec3 shootDir  = unitVec(yCenter1 - wCenter1);
    vec3 bounceDir = unitVec(wCenter2 - wCenter1);

    world_->Add(std::make_shared<Sphere>(vec3(4, 1, 1.5), wCenter1 - shootDir * 7.0, 1.0, materialWhite));
    world_->Add(std::make_shared<Sphere>(wCenter1 + shootDir * 0.9, wCenter1 - shootDir * 1.0, 1.0, materialWhite));
    //world_->Add(std::make_shared<Sphere>(wCenter1, wCenter2, 1.0, materialWhite));
    world_->Add(std::make_shared<Sphere>(vec3(6, 1, 1), yCenter1 + shootDir * 0.9, 1.0, materialYellow));

    printf("WITHOUT BVH:\n");
    uint64_t start = Counter();
    //*world_ = HittableList(std::make_shared<BVHNode>(*world_));
    uint64_t end = Counter();
    printf("\nBVH BUILD TIME: %f\n", (end - start) / 1e9);
}

/*
    camera.lookFrom = vec3(-10, 10, 4) * 2;
    camera.lookAt   = vec3(6, 0.0, 4.0);
    camera.vUp      = vec3(0, 1, 0);

    camera.defocusAngle = 0.1;
    camera.focusDistance = 10.0;
*/

MotionScene::MotionScene() {
    auto ground_material = std::make_shared<Lambertian>(color(0.0, 0.10, 0.07));
    auto material2       = std::make_shared<Lambertian>(color(0.4, 0.2, 0.1));

    auto light = std::make_shared<DiffuseLight>(vec3(0.9, 0.9, 0.8));
    world_->Add(std::make_shared<Sphere>(vec3(10, 25,10), 15, light));

    auto materialWhite  = std::make_shared<Resin>(color(1.0, 1.0, 1.0));
    
    world_->Add(std::make_shared<Sphere>(vec3(0,-1000,0), 1000, ground_material));

    vec3 wCenter1 = vec3(4, 1, 1.5);
    vec3 wCenter2 = vec3(6, 1, 1);

    vec3 shootDir  = unitVec(wCenter2 - wCenter1);

    //world_->Add(std::make_shared<Sphere>(vec3(4, 1, 1.5), wCenter1 + shootDir * 5.0, 1.0, materialWhite));
    //world_->Add(std::make_shared<Sphere>(vec3(4, 1, 4.5), wCenter1 + shootDir * 5.0, 1.0, materialWhite));
    //world_->Add(std::make_shared<Sphere>(vec3(4, 1, -2.5), wCenter1 + shootDir * 5.0, 1.0, materialWhite));

    //world_->Add(std::make_shared<Sphere>(vec3(0, 1, 0), 1.0, materialWhite));
    //world_->Add(std::make_shared<Sphere>(vec3(4, 1, 0), 1.0, materialWhite));
    //world_->Add(std::make_shared<Sphere>(vec3(8, 1, 0), 1.0, materialWhite));
    //world_->Add(std::make_shared<Sphere>(vec3(12, 1, 0), 1.0, materialWhite));

    //world_->Add(std::make_shared<Sphere>(vec3(0, 1, 2), 1.0, materialWhite));
    //world_->Add(std::make_shared<Sphere>(vec3(4, 1, 4), 1.0, materialWhite));
    //world_->Add(std::make_shared<Sphere>(vec3(8, 1, 6), 1.0, materialWhite));
    //world_->Add(std::make_shared<Sphere>(vec3(12, 1, 8), 1.0, materialWhite));

    world_->Add(std::make_shared<Sphere>(vec3( 0, 1, 0), vec3( 0, 1, 2), 1.0, materialWhite));
    world_->Add(std::make_shared<Sphere>(vec3( 4, 1, 0), vec3( 4, 1, 4), 1.0, materialWhite));
    world_->Add(std::make_shared<Sphere>(vec3( 8, 1, 0), vec3( 8, 1, 6), 1.0, materialWhite));
    world_->Add(std::make_shared<Sphere>(vec3(12, 1, 0), vec3(12, 1, 8), 1.0, materialWhite));

    *world_ = HittableList(std::make_shared<BVHNode>(*world_));

}