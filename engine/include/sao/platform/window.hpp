#pragma once

#include <string>

struct SDL_Window;

namespace sao
{
    class Window
    {
    public:
        struct Config
        {
            std::string title = "Sao-1X Application";

            int width = 1280;
            int height = 720;

            bool resizable = true;
        };

        Window();
        ~Window();

        bool create(const Config& config);
        void destroy();

        bool is_open() const;

    private:
        SDL_Window* m_window;
    };
}
