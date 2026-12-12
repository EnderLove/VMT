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

#define SCENE(name) class name : public Scene \
    { \
    public: \
        name(); \
    }; \

SCENE(RtiowScene);
SCENE(TestScene);
SCENE(PoolScene);
SCENE(MotionScene);
SCENE(CheckeredSpheresScene)

#endif // SCENE_H!
