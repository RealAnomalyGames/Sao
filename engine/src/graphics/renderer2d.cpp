#include <sao/graphics/renderer2d.hpp>

#include <sao/graphics/texture.hpp>
#include <sao/platform/window.hpp>

#include <SDL_opengl.h>

#include <algorithm>

namespace sao
{
    Renderer2D::Renderer2D()
        : m_window(nullptr),
          m_clear_red(0.08f),
          m_clear_green(0.08f),
          m_clear_blue(0.12f),
          m_clear_alpha(1.0f),
          m_initialized(false)
    {
    }

    bool Renderer2D::initialize(Window& window)
    {
        if (m_initialized || !window.is_open())
            return false;

        m_window = &window;

        glDisable(GL_DEPTH_TEST);

        glEnable(GL_BLEND);

        glBlendFunc(
            GL_SRC_ALPHA,
            GL_ONE_MINUS_SRC_ALPHA
        );

        glEnable(GL_TEXTURE_2D);

        m_initialized = true;

        return true;
    }

    void Renderer2D::shutdown()
    {
        if (!m_initialized)
            return;

        m_sprites.clear();

        m_window = nullptr;
        m_initialized = false;
    }

    void Renderer2D::begin_frame()
    {
        if (!m_initialized)
            return;

        m_sprites.clear();

        glClearColor(
            m_clear_red,
            m_clear_green,
            m_clear_blue,
            m_clear_alpha
        );

        glClear(GL_COLOR_BUFFER_BIT);
    }

    void Renderer2D::draw_sprite(const Sprite& sprite)
    {
        if (!m_initialized || !sprite.visible)
            return;

        if (sprite.width <= 0.0f ||
            sprite.height <= 0.0f)
            return;

        m_sprites.push_back(sprite);
    }

    void Renderer2D::present()
    {
        if (!m_initialized || !m_window)
            return;

        int width = 0;
        int height = 0;

        m_window->get_drawable_size(width, height);

        if (width <= 0 || height <= 0)
            return;

        glViewport(0, 0, width, height);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();

        float half_width =
            static_cast<float>(width) /
            (2.0f * m_camera.get_zoom());

        float half_height =
            static_cast<float>(height) /
            (2.0f * m_camera.get_zoom());

        glOrtho(
            -half_width,
            half_width,
            -half_height,
            half_height,
            -1.0,
            1.0
        );

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        glTranslatef(
            -m_camera.get_x(),
            -m_camera.get_y(),
            0.0f
        );

        std::stable_sort(
            m_sprites.begin(),
            m_sprites.end(),
            [](const Sprite& a, const Sprite& b)
            {
                return a.layer < b.layer;
            }
        );

        for (const Sprite& sprite : m_sprites)
        {
            render_sprite(sprite);
        }

        m_window->swap_buffers();
    }

    void Renderer2D::render_sprite(const Sprite& sprite)
    {
        glPushMatrix();

        glTranslatef(
            sprite.x,
            sprite.y,
            0.0f
        );

        glRotatef(
            sprite.rotation,
            0.0f,
            0.0f,
            1.0f
        );

        glColor4f(
            sprite.red,
            sprite.green,
            sprite.blue,
            sprite.alpha
        );

        if (sprite.texture &&
            sprite.texture->is_loaded())
        {
            glEnable(GL_TEXTURE_2D);

            glBindTexture(
                GL_TEXTURE_2D,
                sprite.texture->get_id()
            );
        }
        else
        {
            glDisable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, 0);
        }

        float half_width = sprite.width / 2.0f;
        float half_height = sprite.height / 2.0f;

        glBegin(GL_QUADS);

        glTexCoord2f(0.0f, 1.0f);
        glVertex2f(-half_width, -half_height);

        glTexCoord2f(1.0f, 1.0f);
        glVertex2f(half_width, -half_height);

        glTexCoord2f(1.0f, 0.0f);
        glVertex2f(half_width, half_height);

        glTexCoord2f(0.0f, 0.0f);
        glVertex2f(-half_width, half_height);

        glEnd();

        glBindTexture(GL_TEXTURE_2D, 0);
        glEnable(GL_TEXTURE_2D);

        glPopMatrix();
    }

    void Renderer2D::set_camera(const Camera2D& camera)
    {
        m_camera = camera;
    }

    void Renderer2D::set_clear_color(
        float red,
        float green,
        float blue,
        float alpha
    )
    {
        m_clear_red = red;
        m_clear_green = green;
        m_clear_blue = blue;
        m_clear_alpha = alpha;
    }

    bool Renderer2D::is_initialized() const
    {
        return m_initialized;
    }
}
