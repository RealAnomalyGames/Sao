#pragma once

#include <string>

namespace sao
{
    class Texture
    {
    public:
        Texture();
        ~Texture();

        bool load(const std::string& path);
        void unload();

        bool is_loaded() const;

        unsigned int get_id() const;
        int get_width() const;
        int get_height() const;

    private:
        unsigned int m_id;
        int m_width;
        int m_height;
    };
}
