#include <sao/scene/component.hpp>

namespace sao {

Component::Component()
    : m_game_object(nullptr),
      m_enabled(true),
      m_initialized(false) {
}

Component::~Component() {
    destroy();
}

void Component::initialize() {
    if (m_initialized) {
        return;
    }

    if (on_initialize()) {
        m_initialized = true;
    }
}

void Component::update(float delta_time) {
    if (m_enabled && m_initialized) {
        on_update(delta_time);
    }
}

void Component::destroy() {
    if (m_initialized) {
        on_destroy();
        m_initialized = false;
    }
}

void Component::set_enabled(bool enabled) {
    m_enabled = enabled;
}

bool Component::is_enabled() const {
    return m_enabled;
}

bool Component::is_initialized() const {
    return m_initialized;
}

GameObject* Component::get_game_object() const {
    return m_game_object;
}

bool Component::on_initialize() {
    return true;
}

void Component::on_update(float) {
}

void Component::on_destroy() {
}

}
