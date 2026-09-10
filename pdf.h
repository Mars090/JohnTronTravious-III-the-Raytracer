#ifndef PDF_H
#define PDF_H

#include "hittable.h"
#include "onb.h"
#include "constants.h"
#include "vec3.h"

// Probability density function over directions in 3D space, used for
// importance sampling in Monte Carlo path tracing.
class pdf
{
public:
  virtual ~pdf() {}

  virtual double value(const vec3 &direction) const = 0;

  virtual vec3 generate() const = 0;
};

// Uniform sampling over the unit sphere.
class sphere_pdf : public pdf
{
public:
  sphere_pdf() {}

  double value(const vec3 &direction) const override
  {
    return 1 / (4 * pi);
  }

  vec3 generate() const override
  {
    return random_unit_vector();
  }
};

// Cosine-weighted hemisphere distribution around a normal, matching the
// scattering distribution of a Lambertian (diffuse) surface.
class cosine_pdf : public pdf
{
public:
  cosine_pdf(const vec3 &w) : uvw(w) {}

  double value(const vec3 &direction) const override
  {
    auto cosine_theta = dot(unit_vector(direction), uvw.w());
    return std::fmax(0, cosine_theta / pi);
  }

  vec3 generate() const override
  {
    return uvw.transform(random_cosine_direction());
  }

private:
  onb uvw;
};

// Samples directions toward a hittable object (e.g. a light source).
class hittable_pdf : public pdf
{
public:
  hittable_pdf(const hittable &objects, const point3 &origin)
      : objects(objects), origin(origin)
  {
  }

  double value(const vec3 &direction) const override
  {
    return objects.pdf_value(origin, direction);
  }

  vec3 generate() const override
  {
    return objects.random(origin);
  }

private:
  const hittable &objects;
  point3 origin;
};

// Blends two PDFs 50/50 — e.g. light sampling and material sampling — for
// better convergence via multiple importance sampling.
class mixture_pdf : public pdf
{
public:
  mixture_pdf(shared_ptr<pdf> p0, shared_ptr<pdf> p1)
  {
    p[0] = p0;
    p[1] = p1;
  }

  double value(const vec3 &direction) const override
  {
    return 0.5 * p[0]->value(direction) + 0.5 * p[1]->value(direction);
  }

  vec3 generate() const override
  {
    if (random_double() < 0.5)
      return p[0]->generate();
    else
      return p[1]->generate();
  }

private:
  shared_ptr<pdf> p[2];
};

#endif
