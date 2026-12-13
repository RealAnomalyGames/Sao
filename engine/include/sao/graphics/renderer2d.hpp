#pragma once

#include <vector>

#include <sao/graphics/sprite.hpp>
#include <sao/graphics/camera2d.hpp>

namespace sao
{
    class Window;

    class Renderer2D
    {
    public:
        Renderer2D();

        bool initialize(Window& window);
        void shutdown();

        void begin_frame();
        void draw_sprite(const Sprite& sprite);
        void present();

        void set_camera(const Camera2D& camera);

        void set_clear_color(
            float red,
            float green,
            float blue,
            float alpha = 1.0f
        );

        bool is_initialized() const;

    private:
        void render_sprite(const Sprite& sprite);

        Window* m_window;

        Camera2D m_camera;

        std::vector<Sprite> m_sprites;

        float m_clear_red;
        float m_clear_green;
        float m_clear_blue;
        float m_clear_alpha;

        bool m_initialized;
    };
}
