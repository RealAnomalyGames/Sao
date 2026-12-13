#include <iostream>

#include <sao/core/engine.hpp>
#include <sao/platform/application.hpp>

int main()
{
    std::cout << "==============================" << std::endl;
    std::cout << "          Sao-1X" << std::endl;
    std::cout << "     Neptune Corporation" << std::endl;
    std::cout << "==============================" << std::endl;

    // Initialize engine
    sao::Engine engine;

    sao::Engine::Config engine_config;
    engine_config.application_name = "Sao-1X";

    if (!engine.initialize(engine_config))
    {
        std::cerr << "Engine initialization failed."
                  << std::endl;

        return 1;
    }

    // Configure application
    sao::Application application;

    sao::Application::Config config;

    config.window.title = "Sao-1X";
    config.window.width = 1280;
    config.window.height = 720;
    config.window.resizable = true;

    // Initialize application
    if (!application.initialize(config))
    {
        std::cerr << "Application initialization failed: "
                  << application.get_error()
                  << std::endl;

        engine.shutdown();

        return 1;
    }

    std::cout << "Sao-1X initialized successfully."
              << std::endl;

    std::cout << "Application window created."
              << std::endl;

    // Run application
    int result = application.run();

    // Shutdown
    application.shutdown();
    engine.shutdown();

    std::cout << "Sao-1X shut down successfully."
              << std::endl;

    return result;
}
