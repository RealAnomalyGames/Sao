#include <iostream>

#include <sao/core/engine.hpp>
#include <sao/platform/application.hpp>

#include <sao/graphics/renderer2d.hpp>
#include <sao/graphics/sprite.hpp>
#include <sao/graphics/camera2d.hpp>

int main()
{
    std::cout << "==============================" << std::endl;
    std::cout << "          Sao-1X" << std::endl;
    std::cout << "     Neptune Corporation" << std::endl;
    std::cout << "==============================" << std::endl;

    sao::Engine engine;

    sao::Engine::Config engine_config;
    engine_config.application_name = "Sao-1X";

    if (!engine.initialize(engine_config))
    {
        std::cerr << "Engine initialization failed."
                  << std::endl;
        return 1;
    }

    sao::Application application;

    sao::Application::Config config;

    config.window.title = "Sao-1X";
    config.window.width = 1280;
    config.window.height = 720;
    config.window.resizable = true;

    if (!application.initialize(config))
    {
        std::cerr << application.get_error() << std::endl;
        engine.shutdown();
        return 1;
    }

    sao::Renderer2D renderer;

    if (!renderer.initialize(application.get_window()))
    {
        std::cerr << "Renderer initialization failed."
                  << std::endl;

        application.shutdown();
        engine.shutdown();
        return 1;
    }

    // Camera
    sao::Camera2D camera;
    camera.set_position(0.0f, 0.0f);
    camera.set_zoom(1.0f);

    renderer.set_camera(camera);

    // Demonstration sprite
    sao::Sprite sprite;

    sprite.x = 0.0f;
    sprite.y = 0.0f;

    sprite.width = 160.0f;
    sprite.height = 160.0f;

    sprite.red = 0.1f;
    sprite.green = 0.65f;
    sprite.blue = 1.0f;

    sprite.layer = 1;

    // Background
    renderer.set_clear_color(
        0.08f,
        0.08f,
        0.12f,
        1.0f
    );

    // Rendering callback
    application.set_frame_callback([&]()
    {
        renderer.begin_frame();

        renderer.draw_sprite(sprite);

        renderer.present();
    });

    std::cout << "Sao-1X initialized successfully."
              << std::endl;

    std::cout << "2D Renderer initialized."
              << std::endl;

    std::cout << "Rendering demonstration sprite."
              << std::endl;

    int result = application.run();

    renderer.shutdown();
    application.shutdown();
    engine.shutdown();

    std::cout << "Sao-1X shut down successfully."
              << std::endl;

    return result;
}
