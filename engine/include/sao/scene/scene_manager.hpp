#pragma once

#include <memory>
#include <string>
#include <unordered_map>

#include <sao/scene/scene.hpp>

namespace sao {

class SceneManager {
public:
    SceneManager();
    ~SceneManager();

    Scene* create_scene(const std::string& name);
    bool remove_scene(const std::string& name);

    bool set_active_scene(const std::string& name);

    Scene* get_active_scene() const;
    Scene* get_scene(const std::string& name) const;

    void update(float delta_time);
    void clear();

    std::size_t get_scene_count() const;

private:
    std::unordered_map<std::string, std::unique_ptr<Scene>> m_scenes;
    Scene* m_active_scene;
};

}
