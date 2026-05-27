#ifndef SETTINGS_H
#define SETTINGS_H

#include <algorithm>

struct settings {
    double aspect_ratio = 16.0 / 9.0;
    int    image_width  = 400;

    // Image height is derived from the width and aspect ratio, clamped to >= 1.
    int    image_height = std::max(1, int(image_width / aspect_ratio));
};

#endif
