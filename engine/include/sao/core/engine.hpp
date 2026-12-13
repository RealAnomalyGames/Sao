#pragma once

#include <string>

namespace sao
{
    class Engine
    {
    public:
        struct Config
        {
            std::string application_name = "Sao-1X Application";
        };

        Engine();

        bool initialize(const Config& config);
        void shutdown();

        bool is_initialized() const;

        static const char* get_version();

    private:
        Config m_config;
        bool m_initialized;
    };
}
