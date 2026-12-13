#include <sao/platform/window.hpp>

#include <SDL.h>

namespace sao
{
    Window::Window()
        : m_window(nullptr)
    {
    }

    Window::~Window()
    {
        destroy();
    }

    bool Window::create(const Config& config)
    {
        if (m_window != nullptr)
        {
            return false;
        }

        if (config.width <= 0 || config.height <= 0)
        {
            return false;
        }

        Uint32 flags = SDL_WINDOW_SHOWN;

        if (config.resizable)
        {
            flags |= SDL_WINDOW_RESIZABLE;
        }

        m_window = SDL_CreateWindow(
            config.title.c_str(),
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            config.width,
            config.height,
            flags
        );

        return m_window != nullptr;
    }

    void Window::destroy()
    {
        if (m_window != nullptr)
        {
            SDL_DestroyWindow(m_window);
            m_window = nullptr;
        }
    }

    bool Window::is_open() const
    {
        return m_window != nullptr;
    }
}
