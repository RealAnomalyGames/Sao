#include <iostream>

#include <sao/core/engine.hpp>

int tests_passed = 0;
int tests_failed = 0;

void test_result(const char* name, bool result)
{
    if (result)
    {
        std::cout << "[PASS] " << name << std::endl;
        tests_passed++;
    }
    else
    {
        std::cout << "[FAIL] " << name << std::endl;
        tests_failed++;
    }
}

void run_platform_tests();
void run_rendering_tests();
void run_input_tests();
void run_scene_tests();
void run_asset_tests();
void run_audio_tests();

int main()
{
    sao::Engine engine;

    // Test initial state
    test_result(
        "Engine starts uninitialized",
        !engine.is_initialized()
    );

    // Test initialization
    sao::Engine::Config config;
    config.application_name = "Sao-1X Test";

    test_result(
        "Engine initializes successfully",
        engine.initialize(config)
    );

    // Test initialized state
    test_result(
        "Engine reports initialized state",
        engine.is_initialized()
    );

    // Test duplicate initialization
    test_result(
        "Engine rejects duplicate initialization",
        !engine.initialize(config)
    );

    // Test shutdown
    engine.shutdown();

    test_result(
        "Engine shuts down successfully",
        !engine.is_initialized()
    );

    // Test version
    test_result(
        "Engine version is 0.6.0",
        std::string(sao::Engine::get_version()) == "0.6.0"
    );

    run_platform_tests();
    run_rendering_tests();
    run_input_tests();
    run_scene_tests();
    run_asset_tests();
    run_audio_tests();

    std::cout << std::endl;
    std::cout << "==============================" << std::endl;
    std::cout << "Tests passed: " << tests_passed << std::endl;
    std::cout << "Tests failed: " << tests_failed << std::endl;
    std::cout << "==============================" << std::endl;

    return tests_failed == 0 ? 0 : 1;
}
