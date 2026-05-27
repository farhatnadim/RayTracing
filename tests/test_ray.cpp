#include "test_helpers.h"

#include "ray.h"

TEST_CASE("ray stores origin and direction") {
    ray r(point3(1, 2, 3), vec3(4, 5, 6));
    CHECK_VEC(r.origin(), 1, 2, 3);
    CHECK_VEC(r.direction(), 4, 5, 6);
}

TEST_CASE("ray at(t) returns parametric point along the ray") {
    ray r(point3(1, 2, 3), vec3(4, 5, 6));
    CHECK_VEC(r.at(0), 1, 2, 3);
    CHECK_VEC(r.at(1), 5, 7, 9);
    CHECK_VEC(r.at(0.5), 3, 4.5, 6);
    CHECK_VEC(r.at(-1), -3, -3, -3);
}

TEST_CASE("default ray sits at origin with zero direction") {
    ray r;
    CHECK_VEC(r.origin(), 0, 0, 0);
    CHECK_VEC(r.direction(), 0, 0, 0);
}
