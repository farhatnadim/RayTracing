#include "test_helpers.h"

#include "ray_color.h"

TEST_CASE("ray_color: straight up is full sky blue") {
    color c = ray_color(ray(point3(0, 0, 0), vec3(0, 1, 0)));
    CHECK_VEC(c, 0.5, 0.7, 1.0);
}

TEST_CASE("ray_color: straight down is white") {
    color c = ray_color(ray(point3(0, 0, 0), vec3(0, -1, 0)));
    CHECK_VEC(c, 1.0, 1.0, 1.0);
}

TEST_CASE("ray_color: horizontal is the midpoint blend") {
    color c = ray_color(ray(point3(0, 0, 0), vec3(0, 0, -1)));
    CHECK_VEC(c, 0.75, 0.85, 1.0);
}

TEST_CASE("ray_color normalizes direction, so magnitude does not matter") {
    color a = ray_color(ray(point3(0, 0, 0), vec3(0, 1, 0)));
    color b = ray_color(ray(point3(0, 0, 0), vec3(0, 5, 0)));
    CHECK_VEC(b, a.x(), a.y(), a.z());
}
