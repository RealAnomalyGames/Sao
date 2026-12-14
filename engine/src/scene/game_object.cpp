#include <sao/scene/game_object.hpp>

#include <cmath>

namespace sao {

std::uint64_t GameObject::s_next_id = 1;

GameObject::GameObject(const std::string& name)
    : m_id(s_next_id++),
      m_name(name),
      m_active(true),
      m_initialized(false),
      m_parent(nullptr) {
}

GameObject::~GameObject() {
    destroy();
}

GameObject* GameObject::create_child(const std::string& name) {
    auto child = std::make_unique<GameObject>(name);

    child->m_parent = this;

    if (m_initialized) {
        child->initialize();
    }

    GameObject* result = child.get();
    m_children.push_back(std::move(child));

    return result;
}

bool GameObject::remove_child(std::uint64_t id) {
    for (auto it = m_children.begin(); it != m_children.end(); ++it) {
        if ((*it)->get_id() == id) {
            (*it)->destroy();
            m_children.erase(it);
            return true;
        }
    }

    return false;
}

const std::vector<std::unique_ptr<Component>>&
GameObject::get_components() const {
    return m_components;
}

const std::vector<std::unique_ptr<GameObject>>&
GameObject::get_children() const {
    return m_children;
}

void GameObject::initialize() {
    if (m_initialized) {
        return;
    }

    m_initialized = true;

    for (auto& component : m_components) {
        component->initialize();
    }

    for (auto& child : m_children) {
        child->initialize();
    }
}

void GameObject::update(float delta_time) {
    if (!m_active || !m_initialized) {
        return;
    }

    for (auto& component : m_components) {
        component->update(delta_time);
    }

    for (auto& child : m_children) {
        child->update(delta_time);
    }
}

void GameObject::destroy() {
    for (auto& child : m_children) {
        child->destroy();
    }

    for (auto& component : m_components) {
        component->destroy();
    }

    m_initialized = false;
}

void GameObject::set_name(const std::string& name) {
    m_name = name;
}

const std::string& GameObject::get_name() const {
    return m_name;
}

void GameObject::set_active(bool active) {
    m_active = active;
}

bool GameObject::is_active() const {
    return m_active;
}

std::uint64_t GameObject::get_id() const {
    return m_id;
}

GameObject* GameObject::get_parent() const {
    return m_parent;
}

Transform& GameObject::get_transform() {
    return m_transform;
}

const Transform& GameObject::get_transform() const {
    return m_transform;
}

WorldTransform GameObject::get_world_transform() const {
    WorldTransform local = m_transform.get_local_transform();

    if (!m_parent) {
        return local;
    }

    WorldTransform parent = m_parent->get_world_transform();

    const float radians = parent.rotation * 3.14159265358979323846f / 180.0f;

    const float scaled_x = local.x * parent.scale_x;
    const float scaled_y = local.y * parent.scale_y;

    WorldTransform world;

    world.x = parent.x +
        scaled_x * std::cos(radians) -
        scaled_y * std::sin(radians);

    world.y = parent.y +
        scaled_x * std::sin(radians) +
        scaled_y * std::cos(radians);

    world.rotation = parent.rotation + local.rotation;
    world.scale_x = parent.scale_x * local.scale_x;
    world.scale_y = parent.scale_y * local.scale_y;

    return world;
}

}
