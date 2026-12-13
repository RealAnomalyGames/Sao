#include <iostream>

#include <sao/platform/application.hpp>
#include <sao/platform/window.hpp>

extern void test_result(const char* name, bool result);

void run_platform_tests()
{
    sao::Window::Config window_config;

    test_result(
        "Default window width is 1280",
        window_config.width == 1280
    );

    test_result(
        "Default window height is 720",
        window_config.height == 720
    );

    test_result(
        "Window is resizable by default",
        window_config.resizable
    );

    sao::Window window;

    test_result(
        "Window starts closed",
        !window.is_open()
    );

    sao::Application application;

    test_result(
        "Application starts uninitialized",
        !application.is_initialized()
    );

    test_result(
        "Application starts stopped",
        !application.is_running()
    );
}
