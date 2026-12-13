#include <iostream>

#include <sao/core/engine.hpp>

int main()
{
    std::cout << "==============================" << std::endl;
    std::cout << "          Sao-1X" << std::endl;
    std::cout << "     Neptune Corporation" << std::endl;
    std::cout << "==============================" << std::endl;

    sao::Engine engine;

    sao::Engine::Config config;
    config.application_name = "Sao-1X Test Application";

    if (!engine.initialize(config))
    {
        std::cerr << "Failed to initialize Sao-1X."
                  << std::endl;

        return 1;
    }

    std::cout << "Engine initialized successfully."
              << std::endl;

    std::cout << "Engine version: "
              << sao::Engine::get_version()
              << std::endl;

    engine.shutdown();

    std::cout << "Engine shutdown successfully."
              << std::endl;

    return 0;
}
