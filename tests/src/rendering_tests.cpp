
#include <iostream>

#include <sao/graphics/camera2d.hpp>
#include <sao/graphics/sprite.hpp>

extern void test_result(const char* name, bool result);

void run_rendering_tests()
{
    sao::Camera2D camera;

    test_result(
        "Camera default X position",
        camera.get_x() == 0.0f
    );

    test_result(
        "Camera default Y position",
        camera.get_y() == 0.0f
    );

    test_result(
        "Camera default zoom",
        camera.get_zoom() == 1.0f
    );

    camera.set_position(100.0f, 50.0f);

    test_result(
        "Camera position update",
        camera.get_x() == 100.0f &&
        camera.get_y() == 50.0f
    );

    camera.set_zoom(2.0f);

    test_result(
        "Camera zoom update",
        camera.get_zoom() == 2.0f
    );

    camera.set_zoom(0.0f);

    test_result(
        "Camera rejects invalid zoom",
        camera.get_zoom() == 2.0f
    );

    sao::Sprite sprite;

    test_result(
        "Sprite default width",
        sprite.width == 64.0f
    );

    test_result(
        "Sprite default height",
        sprite.height == 64.0f
    );

    test_result(
        "Sprite is visible by default",
        sprite.visible
    );

    test_result(
        "Sprite has default layer zero",
        sprite.layer == 0
    );

    test_result(
        "Sprite has no texture by default",
        sprite.texture == nullptr
    );
}
