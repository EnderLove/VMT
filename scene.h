#ifndef SCENE_H
#define SCENE_H

#include "material.h"
#include "color.h"
#include "sphere.h"
#include "hittable_list.h"

class Scene {
public:
    Scene(){ world_ = new HittableList(); }
    virtual ~Scene(){}
    HittableList* world() const { return world_; }

protected:
    HittableList* world_;
};

class RtiowScene : public Scene {
public:
    RtiowScene() {
        Material* ground_material = new Lambertian(color(0.5, 0.5, 0.5));
        Material* material1       = new Dielectric(vec3(1.0, 1.0, 1.0), 1.5);
        Material* material2       = new Lambertian(color(0.4, 0.2, 0.1));
        Material* material3       = new Metal(color(0.7, 0.6, 0.5), 0.0);

        world_->Add(new Sphere(point3(0,-1000,0), 1000, ground_material));

        for (int a = -11; a < 11; a++) {
            for (int b = -11; b < 11; b++) {
                auto choose_mat = RandomDouble();
                point3 center(a + 0.9 * RandomDouble(), 0.2, b + 0.9 * RandomDouble());

                if ((center - point3(4, 0.2, 0)).Length() > 0.9) {
                    Material* sphere_material;

                    if (choose_mat < 0.8) {
                        // diffuse
                        auto albedo = color::random() * color::random();
                        sphere_material = new Lambertian(albedo);
                        world_->Add(new Sphere(center, 0.2, sphere_material));
                    } else if (choose_mat < 0.95) {
                        // metal
                        auto albedo = color::random(0.5, 1);
                        auto fuzz = RandomDouble(0, 0.5);
                        sphere_material = new Metal(albedo, fuzz);
                        world_->Add(new Sphere(center, 0.2, sphere_material));
                    } else {
                        // glass
                        sphere_material = new Dielectric(vec3(1.0, 1.0, 1.0), 1.5);
                        world_->Add(new Sphere(center, 0.2, sphere_material));
                    }
                }
            }
        }

        world_->Add(new Sphere(point3(0, 1, 0), 1.0, material1));
        world_->Add(new Sphere(point3(-4, 1, 0), 1.0, material2));
        world_->Add(new Sphere(point3(4, 1, 0), 1.0, material3));
    }
};

class TestScene : public Scene {
public:
    TestScene() {
        Material* ground_material = new Lambertian(color(0.9, 0.9, 0.9));
        Material* material1       = new Dielectric(vec3(1.0, 1.0, 1.0), 1.5);
        Material* material2       = new Lambertian(color(0.4, 0.2, 0.1));
        Material* material3       = new Metal(color(0.7, 0.6, 0.5), 0.0);

        Material* light = new  DiffuseLight();

        Material* materialBlue   = new Lambertian(color(0.0, 0.0, 1.0));
        Material* materialRed    = new Lambertian(color(1.0, 1.0, 0.0));
        Material* materialGreen  = new Lambertian(color(0.0, 1.0, 0.0));
        Material* materialViolet = new Lambertian(color(1.0, 0.0, 1.0));
        Material* materialYellow = new Lambertian(color(1.0, 1.0, 0.0));
        
        world_->Add(new Sphere(point3(0,-1000,0), 1000, ground_material));
        world_->Add(new Sphere(point3(0,20,-10), 10, light));

        world_->Add(new Sphere(point3(4, 1, 0), 1.0, material1));
        world_->Add(new Sphere(point3(0, 1, 0), 1.0, materialBlue));
        world_->Add(new Sphere(point3(-4, 1, 0), 1.0, materialGreen));
        world_->Add(new Sphere(point3(-8, 1, 0), 1.0, materialYellow));
        world_->Add(new Sphere(point3(8, 1, 0), 1.0, materialYellow));
        world_->Add(new Sphere(point3(-12, 1, 0), 1.0, materialViolet));
        world_->Add(new Sphere(point3(-16, 1, 0), 1.0, materialRed));
        //world_->Add(new Sphere(point3(4, 1, 0), 1.0, material3));


    }
};

class BallScene: public Scene {
public:
    BallScene() {
        Material* ground_material = new Lambertian(color(0.9, 0.9, 0.9));
        Material* material2       = new Lambertian(color(0.4, 0.2, 0.1));

        Material* light = new  DiffuseLight(vec3(0.9, 0.9, 0.5));

        Material* materialBlue   = new Lambertian(color(0.3, 0.3, 0.9));
        
        world_->Add(new Sphere(point3(0,-1000,0), 1000, ground_material));
        world_->Add(new Sphere(point3(0,20,-10), 10, light));

        world_->Add(new Sphere(point3(-4, 1, 0), 1.0, materialBlue));
        //world_->Add(new Sphere(point3(0, 1, 0), 1.0, materialBlue));
        world_->Add(new Sphere(point3(4, 1, 0), 1.0, materialBlue));
    }
};

#endif // SCENE_H!
