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

class CheckerTexture : public Texture {
public:
	CheckerTexture(double scale, std::shared_ptr<Texture> even, std::shared_ptr<Texture> odd)
		: invScale_(1.0 / scale), even_(even), odd_(odd) {}

	CheckerTexture(double scale, const color& c1, const color& c2)
		: CheckerTexture(scale, std::make_shared<SolidColor>(c1), std::make_shared<SolidColor>(c2)) {}

	color value(double u, double v, const vec3& p) const override {
		auto xInteger = int(std::floor(invScale_ * p.X()));
		auto yInteger = int(std::floor(invScale_ * p.Y()));
		auto zInteger = int(std::floor(invScale_ * p.Z()));

		bool isEven = (xInteger + yInteger + zInteger) % 2 == 0;

		return isEven ? even_->value(u, v, p) : odd_->value(u, v, p);
	}

private:
	double invScale_;
	std::shared_ptr<Texture> even_;
	std::shared_ptr<Texture> odd_;
};

#endif // TEXTURE_H!