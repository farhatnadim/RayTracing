#ifndef TEST_HELPERS_H
#define TEST_HELPERS_H

#include "doctest.h"
#include "vec3.h"

// Compare a vec3 against expected components using a floating point tolerance.
#define CHECK_VEC(v, X, Y, Z)                  \
    do {                                       \
        const vec3 _cv = (v);                  \
        CHECK(_cv.x() == doctest::Approx(X));  \
        CHECK(_cv.y() == doctest::Approx(Y));  \
        CHECK(_cv.z() == doctest::Approx(Z));  \
    } while (0)

#endif
