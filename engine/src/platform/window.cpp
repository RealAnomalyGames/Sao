#include <sao/platform/window.hpp>

#include <SDL.h>

namespace sao
{
    Window::Window()
        : m_window(nullptr),
          m_graphics_context(nullptr)
    {
    }

    Window::~Window()
    {
        destroy();
    }

    bool Window::create(const Config& config)
    {
        if (m_window != nullptr)
            return false;

        if (config.width <= 0 || config.height <= 0)
            return false;

        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
        SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
        SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 0);
        SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE, 8);

        Uint32 flags = SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL;

        if (config.resizable)
            flags |= SDL_WINDOW_RESIZABLE;

        m_window = SDL_CreateWindow(
            config.title.c_str(),
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            config.width,
            config.height,
            flags
        );

        if (!m_window)
            return false;

        SDL_GLContext context = SDL_GL_CreateContext(m_window);

        if (!context)
        {
            destroy();
            return false;
        }

        m_graphics_context = context;

        if (SDL_GL_MakeCurrent(m_window, context) != 0)
        {
            destroy();
            return false;
        }

        SDL_GL_SetSwapInterval(1);

        return true;
    }

    void Window::destroy()
    {
        if (m_graphics_context)
        {
            SDL_GL_DeleteContext(
                static_cast<SDL_GLContext>(m_graphics_context)
            );

            m_graphics_context = nullptr;
        }

        if (m_window)
        {
            SDL_DestroyWindow(m_window);
            m_window = nullptr;
        }
    }

    bool Window::is_open() const
    {
        return m_window != nullptr;
    }

    void Window::swap_buffers()
    {
        if (m_window)
            SDL_GL_SwapWindow(m_window);
    }

    void Window::get_drawable_size(
        int& width,
        int& height
    ) const
    {
        width = 0;
        height = 0;

        if (m_window)
        {
            SDL_GL_GetDrawableSize(
                m_window,
                &width,
                &height
            );
        }
    }
}
