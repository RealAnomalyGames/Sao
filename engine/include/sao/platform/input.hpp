#pragma once

#include <array>

namespace sao {

enum class Key : int {
    A = 4, B, C, D, E, F, G, H, I, J, K, L, M,
    N, O, P, Q, R, S, T, U, V, W, X, Y, Z,

    Escape = 41,
    Space = 44,
    Enter = 40,
    Tab = 43,
    Backspace = 42,

    Right = 79,
    Left = 80,
    Down = 81,
    Up = 82,

    LeftShift = 225,
    RightShift = 229,
    LeftControl = 224,
    RightControl = 228,
    LeftAlt = 226,
    RightAlt = 230
};

enum class MouseButton : int {
    Left = 1,
    Middle = 2,
    Right = 3,
    X1 = 4,
    X2 = 5
};

enum class ControllerButton : int {
    A = 0,
    B,
    X,
    Y,
    Back,
    Guide,
    Start,
    LeftStick,
    RightStick,
    LeftShoulder,
    RightShoulder,
    DPadUp,
    DPadDown,
    DPadLeft,
    DPadRight
};

enum class ControllerAxis : int {
    LeftX = 0,
    LeftY,
    RightX,
    RightY,
    LeftTrigger,
    RightTrigger
};

class InputSystem {
public:
    InputSystem();
    ~InputSystem();

    bool initialize();
    void shutdown();

    void begin_frame();
    void process_event(const void* event);
    void end_frame();

    bool is_key_down(Key key) const;
    bool is_key_pressed(Key key) const;
    bool is_key_released(Key key) const;

    bool is_mouse_button_down(MouseButton button) const;
    bool is_mouse_button_pressed(MouseButton button) const;
    bool is_mouse_button_released(MouseButton button) const;

    int get_mouse_x() const;
    int get_mouse_y() const;
    int get_mouse_delta_x() const;
    int get_mouse_delta_y() const;

    int get_mouse_wheel_x() const;
    int get_mouse_wheel_y() const;

    bool is_controller_connected() const;
    bool is_controller_button_down(ControllerButton button) const;
    bool is_controller_button_pressed(ControllerButton button) const;
    bool is_controller_button_released(ControllerButton button) const;

    float get_controller_axis(ControllerAxis axis) const;

    bool is_initialized() const;

private:
    static constexpr int KEY_COUNT = 512;
    static constexpr int MOUSE_BUTTON_COUNT = 8;
    static constexpr int CONTROLLER_BUTTON_COUNT = 32;
    static constexpr int CONTROLLER_AXIS_COUNT = 6;

    std::array<bool, KEY_COUNT> m_keys;
    std::array<bool, KEY_COUNT> m_keys_pressed;
    std::array<bool, KEY_COUNT> m_keys_released;

    std::array<bool, MOUSE_BUTTON_COUNT> m_mouse_buttons;
    std::array<bool, MOUSE_BUTTON_COUNT> m_mouse_pressed;
    std::array<bool, MOUSE_BUTTON_COUNT> m_mouse_released;

    std::array<bool, CONTROLLER_BUTTON_COUNT> m_controller_buttons;
    std::array<bool, CONTROLLER_BUTTON_COUNT> m_controller_pressed;
    std::array<bool, CONTROLLER_BUTTON_COUNT> m_controller_released;

    std::array<float, CONTROLLER_AXIS_COUNT> m_controller_axes;

    int m_mouse_x;
    int m_mouse_y;
    int m_previous_mouse_x;
    int m_previous_mouse_y;

    int m_mouse_wheel_x;
    int m_mouse_wheel_y;

    void* m_controller;
    int m_controller_instance_id;

    bool m_initialized;
};

}
