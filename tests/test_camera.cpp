#include "test_helpers.h"

#include "camera.h"

TEST_CASE("camera rays all originate at the camera center") {
    camera cam(400, 225);
    CHECK_VEC(cam.get_ray(0, 0).origin(), 0, 0, 0);
    CHECK_VEC(cam.get_ray(200, 112).origin(), 0, 0, 0);
    CHECK_VEC(cam.get_ray(399, 224).origin(), 0, 0, 0);
}

TEST_CASE("camera 2x2 pixel ray directions") {
    // A 2x2 image gives a viewport with clean, hand-computable pixel centers.
    camera cam(2, 2);
    CHECK_VEC(cam.get_ray(0, 0).direction(), -0.5,  0.5, -1);
    CHECK_VEC(cam.get_ray(1, 0).direction(),  0.5,  0.5, -1);
    CHECK_VEC(cam.get_ray(0, 1).direction(), -0.5, -0.5, -1);
    CHECK_VEC(cam.get_ray(1, 1).direction(),  0.5, -0.5, -1);
}
