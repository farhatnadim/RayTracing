#include "doctest.h"

#include "color.h"

#include <sstream>
#include <string>

static std::string write(const color& c) {
    std::ostringstream os;
    write_color(os, c);
    return os.str();
}

TEST_CASE("write_color maps [0,1] components to the byte range") {
    CHECK(write(color(0, 0, 0)) == "0 0 0\n");
    CHECK(write(color(1, 1, 1)) == "255 255 255\n");
    CHECK(write(color(0.5, 0.5, 0.5)) == "127 127 127\n");
    CHECK(write(color(0.5, 0.7, 1.0)) == "127 179 255\n");
}
