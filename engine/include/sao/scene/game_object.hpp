#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include <type_traits>

#include <sao/scene/transform.hpp>
#include <sao/scene/component.hpp>

namespace sao {

class GameObject {
public:
    explicit GameObject(const std::string& name = "GameObject");
    ~GameObject();

    GameObject(const GameObject&) = delete;
    GameObject& operator=(const GameObject&) = delete;

    GameObject* create_child(const std::string& name);
    bool remove_child(std::uint64_t id);

    template<typename T, typename... Args>
    T* add_component(Args&&... args) {
        static_assert(std::is_base_of<Component, T>::value,
                      "T must inherit from Component");

        auto component = std::make_unique<T>(
            std::forward<Args>(args)...
        );

        T* result = component.get();
        result->m_game_object = this;

        if (m_initialized) {
            result->initialize();
        }

        m_components.push_back(std::move(component));
        return result;
    }

    template<typename T>
    T* get_component() const {
        for (const auto& component : m_components) {
            T* result = dynamic_cast<T*>(component.get());

            if (result) {
                return result;
            }
        }

        return nullptr;
    }

    const std::vector<std::unique_ptr<Component>>&
    get_components() const;

    const std::vector<std::unique_ptr<GameObject>>&
    get_children() const;

    void initialize();
    void update(float delta_time);
    void destroy();

    void set_name(const std::string& name);
    const std::string& get_name() const;

    void set_active(bool active);
    bool is_active() const;

    std::uint64_t get_id() const;

    GameObject* get_parent() const;
    Transform& get_transform();
    const Transform& get_transform() const;

    WorldTransform get_world_transform() const;

private:
    static std::uint64_t s_next_id;

    std::uint64_t m_id;
    std::string m_name;

    bool m_active;
    bool m_initialized;

    GameObject* m_parent;

    Transform m_transform;

    std::vector<std::unique_ptr<Component>> m_components;
    std::vector<std::unique_ptr<GameObject>> m_children;
};

}
