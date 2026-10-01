#ifndef MATERIAL_H
#define MATERIAL_H

#include "hittable.h"
#include "rtgeneral.h"
#include "vec3.h"

class Material {
public:
    virtual ~Material() = default;

    virtual bool Scatter(const ray& rayIn, const HitRecord& record, vec3& attenuation, ray& scattered) const {
        return false;
    }
    virtual vec3 Emmited() const { return vec3(0.0, 0.0, 0.0); }
};

class Lambertian : public Material {
public:
    Lambertian(const vec3 albedo) : albedo(albedo) {}

    virtual bool Scatter(const ray& rayIn, const HitRecord& record, vec3& attenuation, ray& scattered) const override {
        auto scatteredDirection = record.normal + RandomUnitVector();
    
        if (scatteredDirection.NearZero()) scatteredDirection = record.normal;

        scattered = ray(record.point, scatteredDirection, rayIn.time());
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

        scattered = ray(record.point, reflectedRay, rayIn.time());
        attenuation = albedo;
        return true;
    }

private:
    vec3 albedo;
    double fuzz;
};

class Dielectric : public Material {
public:
    Dielectric(const vec3 albedo, const double refractionIndex) : albedo(albedo), refractionIndex(refractionIndex) {}

    virtual bool Scatter(const ray& rayIn, const HitRecord& record, vec3& attenuation, ray& scattered) const override {
        attenuation = vec3(1.0, 1.0, 1.0);
        double ri = record.frontFace ? (1.0 / refractionIndex) : refractionIndex;

        vec3 unitDirection = unitVec(rayIn.direction());

        double cosTheta = std::fmin(dot(-unitDirection, record.normal), 1.0);
        double sinTheta = std::sqrt(1.0 - cosTheta * cosTheta);

        bool cannotRefract = ri * sinTheta > 1.0;
        vec3 direction;

        if (cannotRefract || Reflectance(cosTheta, ri) > RandomDouble()) {
            direction = Reflect(unitDirection, record.normal);
        }
        else
            direction = Refract(unitDirection, record.normal, ri);        

        scattered = ray(record.point, direction, rayIn.time());
        attenuation = albedo;
        return true;
    }

private:
    static double Reflectance(double cosine, double refractionIndex) { // Schlick aproximation
        auto r0 = (1 - refractionIndex) / (1 + refractionIndex);
        r0 = r0 * r0;
        return r0 + (1 - r0) * std::pow((1 - cosine), 5);
    }

    double refractionIndex;
    vec3 albedo;
};

class Resin : public Material {
public: 
    Resin(const vec3 albedo) : albedo(albedo) {}

    virtual bool Scatter(const ray& rayIn, const HitRecord& record, vec3& attenuation, ray& scattered) const override {
        attenuation = vec3(1, 1, 1);
        double ri = 1.0 / 1.6;

        vec3 unitDirection = unitVec(rayIn.direction());

        double cosTheta = std::fmin(dot(-unitDirection, record.normal), 1.0);
        double sinTheta = std::sqrt(1.0 - cosTheta * cosTheta);

        bool cannotRefract = ri * sinTheta > 1.0;
        vec3 direction;

        if (cannotRefract || Reflectance(cosTheta, ri) > RandomDouble()) {
            direction = Reflect(unitDirection, record.normal);
            attenuation = vec3(1, 1, 1);
        }
        else {
            direction = record.normal + RandomUnitVector(); 
            attenuation = albedo;
        }
        
        scattered = ray(record.point, direction, rayIn.time());
        return true;
    }

private:
    static double Reflectance(double cosine, double ri) { 
        auto r0 = (1 - ri) / (1 + ri);
        r0 = r0 * r0;
        return r0 + (1 - r0) * std::pow((1 - cosine), 5); 
    }

    vec3 albedo;
};

class DiffuseLight : public Material {
public:
    DiffuseLight(vec3 albedo = vec3(0.0, 0.0, 0.0)) : albedo(albedo) {}

    virtual bool Scatter(const ray& rayIn, const HitRecord& record, vec3& attenuation, ray& scattered) const override { return false; }

    virtual vec3 Emmited() const override {
        //vec3 albedo = vec3(1.0, 1.0, 1.0) * 1.0;
        return albedo;
    }

private:
    vec3 albedo;
    // TODO ADD TEXTURE
};

#endif // MATERIAL_H!
