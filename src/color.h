#ifndef COLOR_H
#define COLOR_H                                                  

#include "ray.h"
#include "vec3.h"

#include <iostream>

using color = vec3;

inline double hit_sphere(const point3 & center, double radius, const ray& r) {
    vec3 oc = r.origin() - center;
    auto a = dot(r.direction(), r.direction());
    auto b = 2.0 * dot(oc, r.direction());
    auto c = dot(oc, oc) - radius*radius;
    auto discriminant = b*b - 4*a*c;
    if (discriminant < 0)
        return -1;
    else
        return (-b - std::sqrt(discriminant)) / (2.0*a);
}

inline void write_color(std::ostream& out, const color& pixel_color) {
    auto r = pixel_color.x();
    auto g = pixel_color.y();
    auto b = pixel_color.z();

    // Translate the [0,1] component values to the byte range [0,255].
    int rbyte = int(255.999 * r);
    int gbyte = int(255.999 * g);
    int bbyte = int(255.999 * b);

    // Write out the pixel color components.
    out << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';
}

inline color ray_color(const ray& r) {
    auto t =  (hit_sphere(point3(0, 0, -1), 0.5, r));
    if ( t > 0.0 )
    {
        vec3 N = unit_vector(r.at(t)-vec3(0,0,-1));
        return 0.5 *color(N.x()+1, N.y()+1, N.z()+1);
    }
    vec3 unit_direction = unit_vector(r.direction());
    auto a = 0.5*(unit_direction.y() + 1.0);
    return (1.0 - a)*color(1.0, 1.0, 1.0) + a*color(0.5, 0.7, 1.0);
}

#endif
