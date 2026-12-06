#ifndef MATERIAL_H
#define MATERIAL_H

#include "hittable.h"
#include "rtgeneral.h"
#include "vec3.h"
#include "texture.h"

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
    Lambertian(const color& albedo) : tex_(std::make_shared<SolidColor>(albedo)) {}
    Lambertian(std::shared_ptr<Texture> tex) : tex_(tex) {}
    virtual bool Scatter(const ray& rayIn, const HitRecord& record, vec3& attenuation, ray& scattered) const override;

private:
    vec3 albedo;
    std::shared_ptr<Texture> tex_;
};

class Metal : public Material {
public:
    Metal(const vec3 albedo, const double fuzz) : albedo(albedo), fuzz(fuzz > 1 ? 1 : fuzz) {}
    virtual bool Scatter(const ray& rayIn, const HitRecord& record, vec3& attenuation, ray& scattered) const override; 

private:
    vec3 albedo;
    double fuzz;
};

class Dielectric : public Material {
public:
    Dielectric(const vec3 albedo, const double refractionIndex) : albedo(albedo), refractionIndex(refractionIndex) {}
    virtual bool Scatter(const ray& rayIn, const HitRecord& record, vec3& attenuation, ray& scattered) const override; 

private:
    static double Reflectance(double cosine, double refractionIndex); 

    double refractionIndex;
    vec3 albedo;
};

class Resin : public Material {
public: 
    Resin(const vec3 albedo) : albedo(albedo) {}
    virtual bool Scatter(const ray& rayIn, const HitRecord& record, vec3& attenuation, ray& scattered) const override; 

private:
    static double Reflectance(double cosine, double ri); 
    vec3 albedo;
};

class DiffuseLight : public Material {
public:
    DiffuseLight(vec3 albedo = vec3(0.0, 0.0, 0.0)) : albedo(albedo) {}

    virtual bool Scatter(const ray& rayIn, const HitRecord& record, vec3& attenuation, ray& scattered) const override { return false; }

    virtual vec3 Emmited() const override { return albedo; }

private:
    vec3 albedo;
    // TODO ADD TEXTURE
};

#endif // MATERIAL_H!
