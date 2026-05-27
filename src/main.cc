#include "camera.h"
#include "color.h"
#include "ray.h"
#include "ray_color.h"
#include "settings.h"
#include "vec3.h"

#include <iostream>

static settings g_settings;

int main() {

    // Image (see the static global g_settings)

    int image_width  = g_settings.image_width;
    int image_height = g_settings.image_height;

    // Camera

    camera cam(image_width, image_height);

    // Render

    std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";

    for (int j = 0; j < image_height; j++) {
        std::clog << "\rScanlines remaining: " << (image_height - j) << ' ' << std::flush;
        for (int i = 0; i < image_width; i++) {
            ray r = cam.get_ray(i, j);
            color pixel_color = ray_color(r);
            write_color(std::cout, pixel_color);
        }
    }

    std::clog << "\rDone.                 \n";
}
