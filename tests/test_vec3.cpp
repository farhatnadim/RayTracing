#include "test_helpers.h"

#include <sstream>

TEST_CASE("vec3 construction and accessors") {
    vec3 zero;
    CHECK_VEC(zero, 0, 0, 0);

    vec3 v(1, 2, 3);
    CHECK(v.x() == doctest::Approx(1));
    CHECK(v.y() == doctest::Approx(2));
    CHECK(v.z() == doctest::Approx(3));
    CHECK(v[0] == doctest::Approx(1));
    CHECK(v[1] == doctest::Approx(2));
    CHECK(v[2] == doctest::Approx(3));
}

TEST_CASE("vec3 mutable subscript") {
    vec3 v(1, 2, 3);
    v[0] = 10;
    v[1] = 20;
    v[2] = 30;
    CHECK_VEC(v, 10, 20, 30);
}

TEST_CASE("vec3 unary minus") {
    CHECK_VEC(-vec3(1, -2, 3), -1, 2, -3);
}

TEST_CASE("vec3 compound assignment") {
    vec3 a(1, 2, 3);
    a += vec3(4, 5, 6);
    CHECK_VEC(a, 5, 7, 9);

    vec3 b(1, 2, 3);
    b *= 2;
    CHECK_VEC(b, 2, 4, 6);

    vec3 c(2, 4, 6);
    c /= 2;
    CHECK_VEC(c, 1, 2, 3);
}

TEST_CASE("vec3 length and length_squared") {
    vec3 v(1, 2, 2);
    CHECK(v.length_squared() == doctest::Approx(9));
    CHECK(v.length() == doctest::Approx(3));
}

TEST_CASE("vec3 binary arithmetic") {
    CHECK_VEC(vec3(1, 2, 3) + vec3(4, 5, 6), 5, 7, 9);
    CHECK_VEC(vec3(4, 5, 6) - vec3(1, 2, 3), 3, 3, 3);
    CHECK_VEC(vec3(1, 2, 3) * vec3(4, 5, 6), 4, 10, 18);
    CHECK_VEC(3.0 * vec3(1, 2, 3), 3, 6, 9);
    CHECK_VEC(vec3(1, 2, 3) * 3.0, 3, 6, 9);
    CHECK_VEC(vec3(2, 4, 6) / 2.0, 1, 2, 3);
}

TEST_CASE("vec3 dot and cross products") {
    CHECK(dot(vec3(1, 2, 3), vec3(4, 5, 6)) == doctest::Approx(32));
    CHECK_VEC(cross(vec3(1, 0, 0), vec3(0, 1, 0)), 0, 0, 1);
    CHECK_VEC(cross(vec3(0, 1, 0), vec3(0, 0, 1)), 1, 0, 0);
    CHECK_VEC(cross(vec3(0, 0, 1), vec3(1, 0, 0)), 0, 1, 0);
}

TEST_CASE("vec3 unit_vector") {
    CHECK_VEC(unit_vector(vec3(3, 0, 0)), 1, 0, 0);
    CHECK(unit_vector(vec3(1, 2, 2)).length() == doctest::Approx(1));
}

TEST_CASE("vec3 stream output") {
    std::ostringstream os;
    os << vec3(1, 2, 3);
    CHECK(os.str() == "1 2 3");
}
