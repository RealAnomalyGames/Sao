#include <sao/graphics/camera2d.hpp>

namespace sao
{
    Camera2D::Camera2D()
        : m_x(0.0f),
          m_y(0.0f),
          m_zoom(1.0f)
    {
    }

    void Camera2D::set_position(float x, float y)
    {
        m_x = x;
        m_y = y;
    }

    void Camera2D::set_zoom(float zoom)
    {
        if (zoom > 0.0f)
            m_zoom = zoom;
    }

    float Camera2D::get_x() const
    {
        return m_x;
    }

    float Camera2D::get_y() const
    {
        return m_y;
    }

    float Camera2D::get_zoom() const
    {
        return m_zoom;
    }
}
