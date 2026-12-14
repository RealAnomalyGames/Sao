#include <sao/scene/scene.hpp>

namespace sao {

Scene::Scene(const std::string& name)
    : m_name(name),
      m_initialized(false) {
}

Scene::~Scene() {
    destroy();
}

GameObject* Scene::create_object(const std::string& name) {
    auto object = std::make_unique<GameObject>(name);

    if (m_initialized) {
        object->initialize();
    }

    GameObject* result = object.get();
    m_objects.push_back(std::move(object));

    return result;
}

bool Scene::remove_object(std::uint64_t id) {
    for (auto it = m_objects.begin(); it != m_objects.end(); ++it) {
        if ((*it)->get_id() == id) {
            (*it)->destroy();
            m_objects.erase(it);
            return true;
        }
    }

    return false;
}

GameObject* Scene::find_in_hierarchy(
    GameObject* object,
    std::uint64_t id
) const {
    if (object->get_id() == id) {
        return object;
    }

    for (const auto& child : object->get_children()) {
        GameObject* result = find_in_hierarchy(child.get(), id);

        if (result) {
            return result;
        }
    }

    return nullptr;
}

GameObject* Scene::find_in_hierarchy(
    GameObject* object,
    const std::string& name
) const {
    if (object->get_name() == name) {
        return object;
    }

    for (const auto& child : object->get_children()) {
        GameObject* result = find_in_hierarchy(child.get(), name);

        if (result) {
            return result;
        }
    }

    return nullptr;
}

GameObject* Scene::find_object(std::uint64_t id) const {
    for (const auto& object : m_objects) {
        GameObject* result = find_in_hierarchy(object.get(), id);

        if (result) {
            return result;
        }
    }

    return nullptr;
}

GameObject* Scene::find_object(const std::string& name) const {
    for (const auto& object : m_objects) {
        GameObject* result = find_in_hierarchy(object.get(), name);

        if (result) {
            return result;
        }
    }

    return nullptr;
}

const std::vector<std::unique_ptr<GameObject>>&
Scene::get_objects() const {
    return m_objects;
}

void Scene::initialize() {
    if (m_initialized) {
        return;
    }

    m_initialized = true;

    for (auto& object : m_objects) {
        object->initialize();
    }
}

void Scene::update(float delta_time) {
    if (!m_initialized) {
        return;
    }

    for (auto& object : m_objects) {
        object->update(delta_time);
    }
}

void Scene::destroy() {
    for (auto& object : m_objects) {
        object->destroy();
    }

    m_initialized = false;
}

const std::string& Scene::get_name() const {
    return m_name;
}

void Scene::set_name(const std::string& name) {
    m_name = name;
}

bool Scene::is_initialized() const {
    return m_initialized;
}

}
