#include <sao/platform/application.hpp>

#include <SDL.h>

namespace sao
{
    Application::Application()
        : m_initialized(false),
          m_running(false)
    {
    }

    Application::~Application()
    {
        shutdown();
    }

    bool Application::initialize(const Config& config)
    {
        if (m_initialized)
        {
            m_error = "Application is already initialized.";
            return false;
        }

        SDL_SetMainReady();

        if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0)
        {
            m_error = SDL_GetError();
            return false;
        }

        if (!m_window.create(config.window))
        {
            m_error = SDL_GetError();

            SDL_Quit();
            return false;
        }

        m_initialized = true;
        m_error.clear();

        return true;
    }

    int Application::run()
    {
        if (!m_initialized)
        {
            m_error = "Application is not initialized.";
            return 1;
        }

        m_running = true;

        SDL_Event event;

        while (m_running)
        {
            while (SDL_PollEvent(&event))
            {
                switch (event.type)
                {
                    case SDL_QUIT:
                        quit();
                        break;

                    case SDL_WINDOWEVENT:
                        if (event.window.event ==
                            SDL_WINDOWEVENT_CLOSE)
                        {
                            quit();
                        }
                        break;

                    default:
                        break;
                }
            }

            if (m_running && m_frame_callback)
            {
                m_frame_callback();
            }

            SDL_Delay(1);
        }

        return 0;
    }

    void Application::quit()
    {
        m_running = false;
    }

    void Application::shutdown()
    {
        quit();

        if (m_initialized)
        {
            m_window.destroy();

            SDL_Quit();

            m_initialized = false;
        }
    }

    bool Application::is_running() const
    {
        return m_running;
    }

    bool Application::is_initialized() const
    {
        return m_initialized;
    }

    const std::string& Application::get_error() const
    {
        return m_error;
    }

    void Application::set_frame_callback(
        std::function<void()> callback
    )
    {
        m_frame_callback = callback;
    }

    Window& Application::get_window()
    {
        return m_window;
    }
}
