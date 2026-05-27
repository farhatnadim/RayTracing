#include "doctest.h"

#include "settings.h"

TEST_CASE("settings default values") {
    settings s;
    CHECK(s.aspect_ratio == doctest::Approx(16.0 / 9.0));
    CHECK(s.image_width == 400);
    CHECK(s.image_height == 225);  // int(400 / (16/9)) == 225
}

TEST_CASE("settings derives image height from width and aspect ratio") {
    settings s{2.0, 800};  // int(800 / 2.0) == 400
    CHECK(s.image_height == 400);
}

TEST_CASE("settings clamps image height to at least 1") {
    settings s{1000.0, 1};  // int(1 / 1000.0) == 0, clamped to 1
    CHECK(s.image_height == 1);
}
