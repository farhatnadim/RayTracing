#include "camera.h"
#include "image.h"
#include "settings.h"

static settings g_settings;

int main(int argc, char** argv) {
    const std::string path = (argc > 1) ? argv[1] : "image.ppm";

    int image_width  = g_settings.image_width;
    int image_height = g_settings.image_height;

    camera cam(image_width, image_height);
    write_image(path, image_width, image_height, cam);
}
