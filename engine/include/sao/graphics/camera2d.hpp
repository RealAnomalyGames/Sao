#pragma once

namespace sao
{
    class Camera2D
    {
    public:
        Camera2D();

        void set_position(float x, float y);
        void set_zoom(float zoom);

        float get_x() const;
        float get_y() const;
        float get_zoom() const;

    private:
        float m_x;
        float m_y;
        float m_zoom;
    };
}
