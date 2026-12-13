#include <sao/platform/input.hpp>

#include <SDL.h>
#include <algorithm>

namespace sao {

InputSystem::InputSystem()
    : m_mouse_x(0),
      m_mouse_y(0),
      m_previous_mouse_x(0),
      m_previous_mouse_y(0),
      m_mouse_wheel_x(0),
      m_mouse_wheel_y(0),
      m_controller(nullptr),
      m_controller_instance_id(-1),
      m_initialized(false) {

    m_keys.fill(false);
    m_keys_pressed.fill(false);
    m_keys_released.fill(false);

    m_mouse_buttons.fill(false);
    m_mouse_pressed.fill(false);
    m_mouse_released.fill(false);

    m_controller_buttons.fill(false);
    m_controller_pressed.fill(false);
    m_controller_released.fill(false);

    m_controller_axes.fill(0.0f);
}

InputSystem::~InputSystem() {
    shutdown();
}

bool InputSystem::initialize() {
    if (m_initialized) {
        return true;
    }

    SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER);

    m_initialized = true;
    return true;
}

void InputSystem::shutdown() {
    if (m_controller) {
        SDL_GameControllerClose(
            static_cast<SDL_GameController*>(m_controller)
        );
        m_controller = nullptr;
    }

    m_controller_instance_id = -1;
    m_initialized = false;
}

void InputSystem::begin_frame() {
    m_keys_pressed.fill(false);
    m_keys_released.fill(false);

    m_mouse_pressed.fill(false);
    m_mouse_released.fill(false);

    m_controller_pressed.fill(false);
    m_controller_released.fill(false);

    m_mouse_wheel_x = 0;
    m_mouse_wheel_y = 0;

    m_previous_mouse_x = m_mouse_x;
    m_previous_mouse_y = m_mouse_y;
}

void InputSystem::process_event(const void* event_data) {
    if (!event_data) {
        return;
    }

    const SDL_Event& event =
        *static_cast<const SDL_Event*>(event_data);

    switch (event.type) {
    case SDL_KEYDOWN: {
        int key = event.key.keysym.scancode;

        if (key >= 0 && key < KEY_COUNT) {
            if (!m_keys[key]) {
                m_keys_pressed[key] = true;
            }

            m_keys[key] = true;
        }
        break;
    }

    case SDL_KEYUP: {
        int key = event.key.keysym.scancode;

        if (key >= 0 && key < KEY_COUNT) {
            if (m_keys[key]) {
                m_keys_released[key] = true;
            }

            m_keys[key] = false;
        }
        break;
    }

    case SDL_MOUSEMOTION:
        m_mouse_x = event.motion.x;
        m_mouse_y = event.motion.y;
        break;

    case SDL_MOUSEBUTTONDOWN: {
        int button = event.button.button;

        if (button >= 0 && button < MOUSE_BUTTON_COUNT) {
            if (!m_mouse_buttons[button]) {
                m_mouse_pressed[button] = true;
            }

            m_mouse_buttons[button] = true;
        }

        m_mouse_x = event.button.x;
        m_mouse_y = event.button.y;
        break;
    }

    case SDL_MOUSEBUTTONUP: {
        int button = event.button.button;

        if (button >= 0 && button < MOUSE_BUTTON_COUNT) {
            if (m_mouse_buttons[button]) {
                m_mouse_released[button] = true;
            }

            m_mouse_buttons[button] = false;
        }

        m_mouse_x = event.button.x;
        m_mouse_y = event.button.y;
        break;
    }

    case SDL_MOUSEWHEEL:
        m_mouse_wheel_x += event.wheel.x;
        m_mouse_wheel_y += event.wheel.y;
        break;

    case SDL_CONTROLLERDEVICEADDED:
        if (!m_controller &&
            SDL_IsGameController(event.cdevice.which)) {

            SDL_GameController* controller =
                SDL_GameControllerOpen(event.cdevice.which);

            if (controller) {
                m_controller = controller;
                m_controller_instance_id =
                    SDL_JoystickInstanceID(
                        SDL_GameControllerGetJoystick(controller)
                    );
            }
        }
        break;

    case SDL_CONTROLLERDEVICEREMOVED:
        if (event.cdevice.which == m_controller_instance_id) {
            if (m_controller) {
                SDL_GameControllerClose(
                    static_cast<SDL_GameController*>(m_controller)
                );
            }

            m_controller = nullptr;
            m_controller_instance_id = -1;

            m_controller_buttons.fill(false);
            m_controller_axes.fill(0.0f);
        }
        break;

    case SDL_CONTROLLERBUTTONDOWN: {
        int button = event.cbutton.button;

        if (event.cbutton.which == m_controller_instance_id &&
            button >= 0 && button < CONTROLLER_BUTTON_COUNT) {

            if (!m_controller_buttons[button]) {
                m_controller_pressed[button] = true;
            }

            m_controller_buttons[button] = true;
        }
        break;
    }

    case SDL_CONTROLLERBUTTONUP: {
        int button = event.cbutton.button;

        if (event.cbutton.which == m_controller_instance_id &&
            button >= 0 && button < CONTROLLER_BUTTON_COUNT) {

            if (m_controller_buttons[button]) {
                m_controller_released[button] = true;
            }

            m_controller_buttons[button] = false;
        }
        break;
    }

    case SDL_WINDOWEVENT:
        if (event.window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
            for (int i = 0; i < KEY_COUNT; ++i) {
                if (m_keys[i]) {
                    m_keys_released[i] = true;
                }
                m_keys[i] = false;
            }

            for (int i = 0; i < MOUSE_BUTTON_COUNT; ++i) {
                if (m_mouse_buttons[i]) {
                    m_mouse_released[i] = true;
                }
                m_mouse_buttons[i] = false;
            }
        }
        break;

    default:
        break;
    }
}

void InputSystem::end_frame() {
    if (!m_controller) {
        return;
    }

    SDL_GameControllerUpdate();

    SDL_GameController* controller =
        static_cast<SDL_GameController*>(m_controller);

    for (int i = 0; i < CONTROLLER_AXIS_COUNT; ++i) {
        Sint16 value = SDL_GameControllerGetAxis(
            controller,
            static_cast<SDL_GameControllerAxis>(i)
        );

        float normalized = 0.0f;

        if (i == SDL_CONTROLLER_AXIS_TRIGGERLEFT ||
            i == SDL_CONTROLLER_AXIS_TRIGGERRIGHT) {
            normalized = static_cast<float>(value) / 32767.0f;
        } else {
            normalized = static_cast<float>(value) / 32768.0f;
        }

        m_controller_axes[i] = std::max(-1.0f,
            std::min(1.0f, normalized));
    }
}

bool InputSystem::is_key_down(Key key) const {
    int index = static_cast<int>(key);
    return index >= 0 && index < KEY_COUNT && m_keys[index];
}

bool InputSystem::is_key_pressed(Key key) const {
    int index = static_cast<int>(key);
    return index >= 0 && index < KEY_COUNT && m_keys_pressed[index];
}

bool InputSystem::is_key_released(Key key) const {
    int index = static_cast<int>(key);
    return index >= 0 && index < KEY_COUNT && m_keys_released[index];
}

bool InputSystem::is_mouse_button_down(MouseButton button) const {
    int index = static_cast<int>(button);
    return index >= 0 && index < MOUSE_BUTTON_COUNT &&
        m_mouse_buttons[index];
}

bool InputSystem::is_mouse_button_pressed(MouseButton button) const {
    int index = static_cast<int>(button);
    return index >= 0 && index < MOUSE_BUTTON_COUNT &&
        m_mouse_pressed[index];
}

bool InputSystem::is_mouse_button_released(MouseButton button) const {
    int index = static_cast<int>(button);
    return index >= 0 && index < MOUSE_BUTTON_COUNT &&
        m_mouse_released[index];
}

int InputSystem::get_mouse_x() const {
    return m_mouse_x;
}

int InputSystem::get_mouse_y() const {
    return m_mouse_y;
}

int InputSystem::get_mouse_delta_x() const {
    return m_mouse_x - m_previous_mouse_x;
}

int InputSystem::get_mouse_delta_y() const {
    return m_mouse_y - m_previous_mouse_y;
}

int InputSystem::get_mouse_wheel_x() const {
    return m_mouse_wheel_x;
}

int InputSystem::get_mouse_wheel_y() const {
    return m_mouse_wheel_y;
}

bool InputSystem::is_controller_connected() const {
    return m_controller != nullptr;
}

bool InputSystem::is_controller_button_down(
    ControllerButton button) const {

    int index = static_cast<int>(button);
    return index >= 0 && index < CONTROLLER_BUTTON_COUNT &&
        m_controller_buttons[index];
}

bool InputSystem::is_controller_button_pressed(
    ControllerButton button) const {

    int index = static_cast<int>(button);
    return index >= 0 && index < CONTROLLER_BUTTON_COUNT &&
        m_controller_pressed[index];
}

bool InputSystem::is_controller_button_released(
    ControllerButton button) const {

    int index = static_cast<int>(button);
    return index >= 0 && index < CONTROLLER_BUTTON_COUNT &&
        m_controller_released[index];
}

float InputSystem::get_controller_axis(ControllerAxis axis) const {
    int index = static_cast<int>(axis);

    return index >= 0 && index < CONTROLLER_AXIS_COUNT
        ? m_controller_axes[index]
        : 0.0f;
}

bool InputSystem::is_initialized() const {
    return m_initialized;
}

}
