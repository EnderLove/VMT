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

    virtual bool Scatter(const ray& rayIn, const HitRecord& record, vec3& attenuation, ray& scattered) const override {
        auto scatteredDirection = record.normal + RandomUnitVector();
    
        if (scatteredDirection.NearZero()) scatteredDirection = record.normal;

        scattered = ray(record.point, scatteredDirection);
        attenuation = albedo;
        return true;
    }

private:
    vec3 albedo;
};

class Metal : public Material {
public:
    Metal(const vec3 albedo, const double fuzz) : albedo(albedo), fuzz(fuzz > 1 ? 1 : fuzz) {}

    virtual bool Scatter(const ray& rayIn, const HitRecord& record, vec3& attenuation, ray& scattered) const override {
        auto reflectedRay = Reflect(rayIn.direction(), record.normal);
        reflectedRay = unitVec(reflectedRay) + (fuzz * RandomUnitVector());

        scattered = ray(record.point, reflectedRay);
        attenuation = albedo;
        return true;
    }

private:
    vec3 albedo;
    double fuzz;
};

class Dielectric : public Material {
public:
    Dielectric(const double refractionIndex) : refractionIndex(refractionIndex) {}

    virtual bool Scatter(const ray& rayIn, const HitRecord& record, vec3& attenuation, ray& scattered) const override {
        attenuation = vec3(1.0, 1.0, 1.0);
        double ri = record.frontFace ? (1.0 / refractionIndex) : refractionIndex;

        vec3 unitDirection = unitVec(rayIn.direction());

        double cosTheta = std::fmin(dot(-unitDirection, record.normal), 1.0);
        double sinTheta = std::sqrt(1.0 - cosTheta * cosTheta);

        bool cannotRefract = ri * sinTheta > 1.0;
        vec3 direction;

        if (cannotRefract)
            direction = Reflect(unitDirection, record.normal);
        else
            direction = Refract(unitDirection, record.normal, ri);        

        scattered = ray(record.point, direction);
        return true;
    }

private:
    double refractionIndex;
};

#endif // MATERIAL_H!
