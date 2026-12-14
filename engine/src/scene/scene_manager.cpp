#include <sao/scene/scene_manager.hpp>

namespace sao {

SceneManager::SceneManager()
    : m_active_scene(nullptr) {
}

SceneManager::~SceneManager() {
    clear();
}

Scene* SceneManager::create_scene(const std::string& name) {
    if (name.empty() || m_scenes.count(name) != 0) {
        return nullptr;
    }

    auto scene = std::make_unique<Scene>(name);
    Scene* result = scene.get();

    m_scenes.emplace(name, std::move(scene));

    return result;
}

bool SceneManager::remove_scene(const std::string& name) {
    auto it = m_scenes.find(name);

    if (it == m_scenes.end()) {
        return false;
    }

    if (m_active_scene == it->second.get()) {
        m_active_scene->destroy();
        m_active_scene = nullptr;
    }

    m_scenes.erase(it);
    return true;
}

bool SceneManager::set_active_scene(const std::string& name) {
    auto it = m_scenes.find(name);

    if (it == m_scenes.end()) {
        return false;
    }

    if (m_active_scene == it->second.get()) {
        return true;
    }

    if (m_active_scene) {
        m_active_scene->destroy();
    }

    m_active_scene = it->second.get();
    m_active_scene->initialize();

    return true;
}

Scene* SceneManager::get_active_scene() const {
    return m_active_scene;
}

Scene* SceneManager::get_scene(const std::string& name) const {
    auto it = m_scenes.find(name);

    return it == m_scenes.end() ? nullptr : it->second.get();
}

void SceneManager::update(float delta_time) {
    if (m_active_scene) {
        m_active_scene->update(delta_time);
    }
}

void SceneManager::clear() {
    if (m_active_scene) {
        m_active_scene->destroy();
        m_active_scene = nullptr;
    }

    m_scenes.clear();
}

std::size_t SceneManager::get_scene_count() const {
    return m_scenes.size();
}

}
