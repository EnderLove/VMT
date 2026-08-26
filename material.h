#ifndef MATERIAL_H
#define MATERIAL_H

#include "hittable.h"
#include "vec3.h"

class Material {
public:
    virtual ~Material() = default;

    virtual bool Scatter(const ray& rayIn, const HitRecord& record, vec3& attenuation, ray& scattered) const {
        return false;
    }
};

class Lambertian : public Material {
public:
    Lambertian(const vec3 albedo) : albedo(albedo) {}

    virtual bool Scatter(const ray& rayIn, const HitRecord& record, vec3& attunuation, ray& scattered) const override {
        auto scatteredDirection = record.normal + RandomUnitVector();
    
        if (scatteredDirection.NearZero()) scatteredDirection = record.normal;

        scattered = ray(record.point, scatteredDirection);
        attunuation = albedo;
        return true;
    }

private:
    vec3 albedo;
};

#endif // MATERIAL_H!
