#include <sao/core/engine.hpp>

namespace sao {

Engine::Engine()
    : m_initialized(false) {
}

bool Engine::initialize(const Config& config) {
    if (m_initialized) {
        return false;
    }

    m_config = config;
    m_initialized = true;

    return true;
}

void Engine::update(float delta_time) {
    if (!m_initialized) {
        return;
    }

    m_scenes.update(delta_time);
}

void Engine::shutdown() {
    m_scenes.clear();

    m_audio.shutdown();

    // Must be called while the graphics context is still alive.
    m_assets.clear();

    m_initialized = false;
}

bool Engine::is_initialized() const {
    return m_initialized;
}

SceneManager& Engine::scenes() {
    return m_scenes;
}

const SceneManager& Engine::scenes() const {
    return m_scenes;
}

AssetManager& Engine::assets() {
    return m_assets;
}

const AssetManager& Engine::assets() const {
    return m_assets;
}

AudioManager& Engine::audio() {
    return m_audio;
}

const AudioManager& Engine::audio() const {
    return m_audio;
}

const char* Engine::get_version() {
    return "0.7.0";
}

}
