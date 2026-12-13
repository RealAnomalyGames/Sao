#include <sao/core/engine.hpp>

namespace sao
{
    Engine::Engine()
        : m_initialized(false)
    {
    }

    bool Engine::initialize(const Config& config)
    {
        if (m_initialized)
        {
            return false;
        }

        m_config = config;
        m_initialized = true;

        return true;
    }

    void Engine::shutdown()
    {
        if (!m_initialized)
        {
            return;
        }

        m_initialized = false;
    }

    bool Engine::is_initialized() const
    {
        return m_initialized;
    }

    const char* Engine::get_version()
    {
        return "0.1.0";
    }
}
