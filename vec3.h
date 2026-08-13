#ifndef VEC3_H
#define VEC3_H

#include <cmath>
#include <iostream>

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

#endif // VEC3_H!
