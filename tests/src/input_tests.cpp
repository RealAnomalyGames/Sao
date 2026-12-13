#include <sao/platform/input.hpp>

#include <SDL.h>

extern void test_result(const char* name, bool result);

void run_input_tests() {
    sao::InputSystem input;

    test_result(
        "Input starts uninitialized",
        !input.is_initialized()
    );

    test_result(
        "Keyboard starts released",
        !input.is_key_down(sao::Key::A)
    );

    test_result(
        "Mouse starts released",
        !input.is_mouse_button_down(sao::MouseButton::Left)
    );

    test_result(
        "Controller starts disconnected",
        !input.is_controller_connected()
    );

    test_result(
        "Controller axis starts at zero",
        input.get_controller_axis(sao::ControllerAxis::LeftX) == 0.0f
    );

    SDL_Event event{};

    event.type = SDL_KEYDOWN;
    event.key.keysym.scancode = SDL_SCANCODE_A;
    input.process_event(&event);

    test_result(
        "Keyboard detects key press",
        input.is_key_pressed(sao::Key::A)
    );

    test_result(
        "Keyboard detects held key",
        input.is_key_down(sao::Key::A)
    );

    input.begin_frame();

    test_result(
        "Keyboard press state resets next frame",
        !input.is_key_pressed(sao::Key::A)
    );

    test_result(
        "Keyboard held state persists",
        input.is_key_down(sao::Key::A)
    );

    event = {};
    event.type = SDL_KEYUP;
    event.key.keysym.scancode = SDL_SCANCODE_A;
    input.process_event(&event);

    test_result(
        "Keyboard detects key release",
        input.is_key_released(sao::Key::A)
    );

    test_result(
        "Keyboard no longer holds released key",
        !input.is_key_down(sao::Key::A)
    );

    event = {};
    event.type = SDL_MOUSEBUTTONDOWN;
    event.button.button = SDL_BUTTON_LEFT;
    input.process_event(&event);

    test_result(
        "Mouse detects button press",
        input.is_mouse_button_pressed(sao::MouseButton::Left)
    );

    test_result(
        "Mouse detects held button",
        input.is_mouse_button_down(sao::MouseButton::Left)
    );

    event = {};
    event.type = SDL_MOUSEMOTION;
    event.motion.x = 100;
    event.motion.y = 200;
    input.process_event(&event);

    test_result(
        "Mouse detects horizontal position",
        input.get_mouse_x() == 100
    );

    test_result(
        "Mouse detects vertical position",
        input.get_mouse_y() == 200
    );

    event = {};
    event.type = SDL_MOUSEWHEEL;
    event.wheel.x = 1;
    event.wheel.y = 2;
    input.process_event(&event);

    test_result(
        "Mouse detects horizontal wheel movement",
        input.get_mouse_wheel_x() == 1
    );

    test_result(
        "Mouse detects vertical wheel movement",
        input.get_mouse_wheel_y() == 2
    );
}
