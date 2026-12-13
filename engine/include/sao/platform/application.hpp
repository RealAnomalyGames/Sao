
#pragma once

#include <functional>
#include <string>

#include <sao/platform/window.hpp>
#include <sao/platform/input.hpp>

namespace sao {

class Application {
public:
    struct Config {
        Window::Config window;
    };

    Application();
    ~Application();

    bool initialize(const Config& config);
    int run();

    void quit();
    void shutdown();

    void set_frame_callback(std::function<void()> callback);

    Window& get_window();
    InputSystem& get_input();

    bool is_running() const;
    bool is_initialized() const;

    const std::string& get_error() const;

private:
    Window m_window;
    InputSystem m_input;

    bool m_initialized;
    bool m_running;

    std::string m_error;
    std::function<void()> m_frame_callback;
};

}
