#include "doctest.h"

#include "camera.h"
#include "image.h"

#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>

static std::string slurp(const std::string& path) {
    std::ifstream in(path);
    std::stringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

TEST_CASE("write_image produces a valid PPM file at the given path") {
    const std::string path = "/tmp/test_write_image.ppm";
    std::remove(path.c_str());

    camera cam(2, 2);
    write_image(path, 2, 2, cam);

    std::istringstream iss(slurp(path));

    std::string magic;
    int w = 0, h = 0, maxval = 0;
    iss >> magic >> w >> h >> maxval;
    CHECK(magic == "P3");
    CHECK(w == 2);
    CHECK(h == 2);
    CHECK(maxval == 255);

    // After the header, 2*2 pixels = 12 integer components must follow.
    int count = 0, val = 0;
    while (iss >> val) {
        CHECK(val >= 0);
        CHECK(val <= 255);
        ++count;
    }
    CHECK(count == 12);

    std::remove(path.c_str());
}

TEST_CASE("write_image: a 1x1 camera ray pointing at the sphere yields a red pixel") {
    const std::string path = "/tmp/test_write_image_red.ppm";
    std::remove(path.c_str());

    // The single pixel of a 1x1 camera looks straight down -z, where the
    // ray_color sphere lives, so the lone pixel should come out pure red.
    camera cam(1, 1);
    write_image(path, 1, 1, cam);

    std::istringstream iss(slurp(path));
    std::string magic;
    int w, h, maxval, r, g, b;
    iss >> magic >> w >> h >> maxval >> r >> g >> b;
    CHECK(r == 255);
    CHECK(g == 0);
    CHECK(b == 0);

    std::remove(path.c_str());
}
