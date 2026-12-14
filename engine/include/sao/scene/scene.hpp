#pragma once

#include <memory>
#include <string>
#include <vector>
#include <cstdint>

#include <sao/scene/game_object.hpp>

namespace sao {

class Scene {
public:
    explicit Scene(const std::string& name = "Scene");
    ~Scene();

    Scene(const Scene&) = delete;
    Scene& operator=(const Scene&) = delete;

    GameObject* create_object(const std::string& name);
    bool remove_object(std::uint64_t id);

    GameObject* find_object(std::uint64_t id) const;
    GameObject* find_object(const std::string& name) const;

    const std::vector<std::unique_ptr<GameObject>>&
    get_objects() const;

    void initialize();
    void update(float delta_time);
    void destroy();

    const std::string& get_name() const;
    void set_name(const std::string& name);

    bool is_initialized() const;

private:
    std::string m_name;
    bool m_initialized;

    std::vector<std::unique_ptr<GameObject>> m_objects;

    GameObject* find_in_hierarchy(
        GameObject* object,
        std::uint64_t id
    ) const;

    GameObject* find_in_hierarchy(
        GameObject* object,
        const std::string& name
    ) const;
};

}
