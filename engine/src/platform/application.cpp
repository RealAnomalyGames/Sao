#include <sao/platform/application.hpp>

#include <SDL.h>

namespace sao {

Application::Application()
    : m_initialized(false),
      m_running(false) {
}

Application::~Application() {
    shutdown();
}

bool Application::initialize(const Config& config) {
    if (m_initialized) {
        m_error = "Application is already initialized.";
        return false;
    }

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) {
        m_error = SDL_GetError();
        return false;
    }

    if (!m_input.initialize()) {
        m_error = "Failed to initialize input system.";
        SDL_Quit();
        return false;
    }

    if (!m_window.create(config.window)) {
        m_error = SDL_GetError();
        m_input.shutdown();
        SDL_Quit();
        return false;
    }

    m_initialized = true;
    m_running = false;
    m_error.clear();

    return true;
}

int Application::run() {
    if (!m_initialized) {
        m_error = "Application is not initialized.";
        return -1;
    }

    m_running = true;

    while (m_running) {
        m_input.begin_frame();

        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            m_input.process_event(&event);

            if (event.type == SDL_QUIT) {
                m_running = false;
            }

            if (event.type == SDL_WINDOWEVENT &&
                event.window.event == SDL_WINDOWEVENT_CLOSE) {
                m_running = false;
            }
        }

        m_input.end_frame();

        if (m_running && m_frame_callback) {
            m_frame_callback();
        }

        SDL_Delay(1);
    }

    return 0;
}

void Application::quit() {
    m_running = false;
}

void Application::shutdown() {
    m_running = false;

    m_input.shutdown();
    m_window.destroy();

    if (m_initialized) {
        SDL_Quit();
    }

    m_initialized = false;
}

void Application::set_frame_callback(
    std::function<void()> callback) {
    m_frame_callback = callback;
}

Window& Application::get_window() {
    return m_window;
}

InputSystem& Application::get_input() {
    return m_input;
}

bool Application::is_running() const {
    return m_running;
}

bool Application::is_initialized() const {
    return m_initialized;
}

const std::string& Application::get_error() const {
    return m_error;
}

}
