#include "material.h"

bool Lambertian::Scatter(const ray& rayIn, const HitRecord& record, vec3& attenuation, ray& scattered) const {
    auto scatteredDirection = record.normal + RandomUnitVector();

    if (scatteredDirection.NearZero()) scatteredDirection = record.normal;

    scattered = ray(record.point, scatteredDirection, rayIn.time());
    attenuation = tex_->value(record.u, record.v, record.point); 
    return true;
}


bool Metal::Scatter(const ray& rayIn, const HitRecord& record, vec3& attenuation, ray& scattered) const {
    auto reflectedRay = Reflect(rayIn.direction(), record.normal);
    reflectedRay = unitVec(reflectedRay) + (fuzz * RandomUnitVector());

    scattered = ray(record.point, reflectedRay, rayIn.time());
    attenuation = albedo;
    return true;
}


bool Dielectric::Scatter(const ray& rayIn, const HitRecord& record, vec3& attenuation, ray& scattered) const {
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

double Dielectric::Reflectance(double cosine, double refractionIndex) { // Schlick aproximation
    auto r0 = (1 - refractionIndex) / (1 + refractionIndex);
    r0 = r0 * r0;
    return r0 + (1 - r0) * std::pow((1 - cosine), 5);
}


bool Resin::Scatter(const ray& rayIn, const HitRecord& record, vec3& attenuation, ray& scattered) const {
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

double Resin::Reflectance(double cosine, double ri) { 
    auto r0 = (1 - ri) / (1 + ri);
    r0 = r0 * r0;
    return r0 + (1 - r0) * std::pow((1 - cosine), 5); 
}
