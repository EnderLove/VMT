#ifndef VEC3_H
#define VEC3_H

#include <cmath>
#include <iostream>

#include "rtgeneral.h"

class vec3 {
public:
    double e[3];

    vec3() : e{0.0f, 0.0f, 0.0f} {}
    vec3(double e0, double e1, double e2) : e{e0, e1, e2} {}

    double X() const { return e[0]; } 
    double Y() const { return e[1]; } 
    double Z() const { return e[2]; } 

    vec3 operator - () const { return vec3(-e[0], -e[1], -e[2]); }
    double operator [] (int i) const { return e[i]; }
    double& operator [] (int i) { return e[i]; }

    vec3& operator += (const vec3& v) {
        e[0] += v.e[0];
        e[1] += v.e[1];
        e[2] += v.e[2];
        return *this; // Why the pointer
    }

    vec3& operator *= (double t) {
        e[0] *= t;
        e[1] *= t;
        e[2] *= t;
        return *this;
    }

    vec3& operator /= (double t) {
        return *this *= 1 / t;
    }

    double Length() const { return std::sqrt(LengthSquared()); }
    double LengthSquared() const { return (e[0] * e[0]) + (e[1] * e[1]) + (e[2] * e[2]); }

    bool NearZero() const {
        auto s = 1e-8;
        return (std::fabs(e[0]) < s) && (std::fabs(e[1]) < s) && (std::fabs(e[2]) < s); 
    }

    static vec3 random() { return vec3(RandomDouble(), RandomDouble(), RandomDouble()); } 
    static vec3 random(double min, double max) { return vec3(RandomDouble(min, max), RandomDouble(min, max), RandomDouble(min, max)); }
};

using point3 = vec3;

// Unitlity functions (independent from the class, should consider this for my other math libs)

inline std::ostream& operator << (std::ostream& out, const vec3& v) {
    return out << v.e[0] << ' ' << v.e[1] << ' ' << v.e[2] << '\n';
}

inline vec3 operator + (const vec3& u, const vec3& v) {
    return vec3(u.e[0] + v.e[0], u.e[1] + v.e[1], u.e[2] + v.e[2]);
}

inline vec3 operator - (const vec3& u, const vec3& v) {
    return vec3(u.e[0] - v.e[0], u.e[1] - v.e[1], u.e[2] - v.e[2]);
}

inline vec3 operator * (const vec3& u, const vec3& v) { // I don't think this is okey... 
    return vec3(u.e[0] * v.e[0], u.e[1] * v.e[1], u.e[2] * v.e[2]);
}

inline vec3 operator * (double t, const vec3& v) {
    return vec3(t * v.e[0], t * v.e[1], t * v.e[2]);
}

inline vec3 operator * (const vec3& v, double t) { return t * v; }

inline vec3 operator / (const vec3& v, double t) { return (1 / t) * v; }

inline double dot (const vec3& u, const vec3& v) {
    return u.e[0] * v.e[0] + u.e[1] * v.e[1] + u.e[2] * v.e[2];
}

inline vec3 cross (const vec3& u, const vec3& v) {
    return vec3(u.e[1] * v.e[2] - u.e[2] * v.e[1],
                u.e[2] * v.e[0] - u.e[0] * v.e[2],
                u.e[0] * v.e[1] - u.e[1] * v.e[0]);
}

inline vec3 unitVec(const vec3& v) { return v / v.Length(); }

inline vec3 RandomInUnitDisk() {
    while (true) {
        vec3 p = vec3(RandomDouble(-1, 1), RandomDouble(-1, 1), 0.0);
        if (p.LengthSquared() < 1) return p;
    }
}

inline vec3 RandomUnitVector() {
    while (true) {
        auto p = vec3::random(-1, 1);
        auto lensq = p.LengthSquared();
        if (1e-160 < lensq && lensq <= 1){
            return p / sqrt(lensq);
        }
    }
}

inline vec3 RandomOnHemisphere(const vec3& normal) {
    vec3 onUnitSphere = RandomUnitVector();
    if (dot(onUnitSphere, normal) > 0.0) {
        return onUnitSphere;
    }
    else {
        return -onUnitSphere;
    }
}

inline vec3 Reflect(const vec3& v, const vec3& n) { return v - 2 * dot(v, n) * n; } // Vector reflection 
                                                                                          
inline vec3 Refract(const vec3& uv, const vec3& n, double etai_over_etat) {
    auto cosTheta = std::fmin(dot(-uv, n), 1.0);
    vec3 rOutPerpendicullar = etai_over_etat * (uv + cosTheta * n);
    vec3 rOutParallel = -std::sqrt(std::fabs(1.0 - rOutPerpendicullar.LengthSquared())) * n;
    return rOutParallel + rOutPerpendicullar;
}

#endif // VEC3_H!
