#pragma once

#include <string>

#include <sao/scene/scene_manager.hpp>

namespace sao {

class Engine {
public:
    struct Config {
        std::string application_name = "Sao-1X Application";
    };

    Engine();

    bool initialize(const Config& config);
    void update(float delta_time);
    void shutdown();

    bool is_initialized() const;

    SceneManager& scenes();
    const SceneManager& scenes() const;

    static const char* get_version();

private:
    Config m_config;
    SceneManager m_scenes;
    bool m_initialized;
};

}
