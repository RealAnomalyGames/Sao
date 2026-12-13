#include <iostream>

#include <sao/core/engine.hpp>
#include <sao/platform/application.hpp>

#include <sao/graphics/renderer2d.hpp>
#include <sao/graphics/sprite.hpp>
#include <sao/graphics/camera2d.hpp>

int main() {
    sao::Engine engine;

    sao::Engine::Config engine_config;
    engine_config.application_name = "Sao-1X";

    if (!engine.initialize(engine_config)) {
        std::cerr << "Engine initialization failed.\n";
        return 1;
    }

    sao::Application application;
    sao::Application::Config app_config;

    app_config.window.title = "Sao-1X";
    app_config.window.width = 1280;
    app_config.window.height = 720;

    if (!application.initialize(app_config)) {
        std::cerr << "Application initialization failed: "
                  << application.get_error() << "\n";

        engine.shutdown();
        return 1;
    }

    sao::Renderer2D renderer;

    if (!renderer.initialize(application.get_window())) {
        std::cerr << "Renderer initialization failed.\n";

        application.shutdown();
        engine.shutdown();
        return 1;
    }

    sao::Camera2D camera;
    renderer.set_camera(camera);

    sao::Sprite sprite;
    sprite.x = 0.0f;
    sprite.y = 0.0f;
    sprite.width = 160.0f;
    sprite.height = 160.0f;
    sprite.red = 0.1f;
    sprite.green = 0.65f;
    sprite.blue = 1.0f;
    sprite.layer = 1;

    renderer.set_clear_color(0.08f, 0.08f, 0.12f, 1.0f);

    sao::InputSystem& input = application.get_input();

    application.set_frame_callback([&]() {
        const float speed = 4.0f;

        if (input.is_key_down(sao::Key::W) ||
            input.is_key_down(sao::Key::Up)) {
            sprite.y += speed;
        }

        if (input.is_key_down(sao::Key::S) ||
            input.is_key_down(sao::Key::Down)) {
            sprite.y -= speed;
        }

        if (input.is_key_down(sao::Key::A) ||
            input.is_key_down(sao::Key::Left)) {
            sprite.x -= speed;
        }

        if (input.is_key_down(sao::Key::D) ||
            input.is_key_down(sao::Key::Right)) {
            sprite.x += speed;
        }

        if (input.is_key_down(sao::Key::Escape)) {
            application.quit();
        }

        sprite.x += input.get_controller_axis(
            sao::ControllerAxis::LeftX) * speed;

        sprite.y -= input.get_controller_axis(
            sao::ControllerAxis::LeftY) * speed;

        renderer.begin_frame();
        renderer.draw_sprite(sprite);
        renderer.present();
    });

    std::cout << "Sao-1X initialized.\n";
    std::cout << "Use WASD or arrow keys to move the square.\n";
    std::cout << "A controller's left stick also moves the square.\n";
    std::cout << "Press Escape to quit.\n";

    application.run();

    renderer.shutdown();
    application.shutdown();
    engine.shutdown();

    return 0;
}
