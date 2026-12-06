#ifndef TEXTURE_H
#define TEXTURE_H

#include "vec3.h"
#include "color.h"

class Texture {
public:
	virtual ~Texture() = default;
	virtual color value(double u, double v, const vec3& p) const = 0;
};

class SolidColor : public Texture {
public:
	SolidColor(const color& albedo) : albedo_(albedo) {}
	SolidColor(double red, double green, double blue) : SolidColor(color(red, green, blue)) {}

	color value(double u, double v, const vec3& p) const override { return albedo_; }

private:
	color albedo_;
};

#endif // TEXTURE_H!