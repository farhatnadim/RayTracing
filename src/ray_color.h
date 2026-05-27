#ifndef RAY_COLOR_H
#define RAY_COLOR_H

#include "color.h"
#include "ray.h"
#include "vec3.h"

// Background gradient: blend white to sky blue based on the ray's height.
inline color ray_color(const ray& r) {
    vec3 unit_direction = unit_vector(r.direction());
    auto a = 0.5*(unit_direction.y() + 1.0);
    return (1.0-a)*color(1.0, 1.0, 1.0) + a*color(0.5, 0.7, 1.0);
}

#endif
