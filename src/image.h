#ifndef IMAGE_H
#define IMAGE_H

#include "camera.h"
#include "color.h"
#include "ray.h"

#include <fstream>
#include <iostream>
#include <string>

// Render the scene through `cam` and write a PPM file at `path`.
inline void write_image(const std::string& path,
                        int image_width,
                        int image_height,
                        const camera& cam) {
    std::ofstream out(path);

    out << "P3\n" << image_width << ' ' << image_height << "\n255\n";

    for (int j = 0; j < image_height; j++) {
        std::clog << "\rScanlines remaining: " << (image_height - j) << ' ' << std::flush;
        for (int i = 0; i < image_width; i++) {
            ray r = cam.get_ray(i, j);
            color pixel_color = ray_color(r);
            write_color(out, pixel_color);
        }
    }

    std::clog << "\rDone.                 \n";
}

#endif
