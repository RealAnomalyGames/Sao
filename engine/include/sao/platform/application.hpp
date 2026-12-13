#pragma once

#include <string>
#include <functional>

#include <sao/platform/window.hpp>

namespace sao
{
    class Application
    {
    public:
        struct Config
        {
            Window::Config window;
        };

        Application();
        ~Application();

        bool initialize(const Config& config);

        int run();

        void quit();
        void shutdown();

        bool is_running() const;
        bool is_initialized() const;

        const std::string& get_error() const;

    private:
        Window m_window;

        bool m_initialized;
        bool m_running;

        std::string m_error;
    };
}
