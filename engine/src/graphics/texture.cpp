#include "sao/graphics/texture.hpp"

#include <SDL.h>
#include <SDL_image.h>
#include <SDL_opengl.h>

namespace sao
{
    Texture::Texture()
        : m_id(0),
          m_width(0),
          m_height(0)
    {
    }

    Texture::~Texture()
    {
        unload();
    }

    bool Texture::load(const std::string& path)
    {
        unload();

        SDL_Surface* original = IMG_Load(path.c_str());

        if (!original)
        {
            return false;
        }

        SDL_Surface* surface = SDL_ConvertSurfaceFormat(
            original,
            SDL_PIXELFORMAT_RGBA32,
            0
        );

        SDL_FreeSurface(original);

        if (!surface)
        {
            return false;
        }

        glGenTextures(1, &m_id);
        glBindTexture(GL_TEXTURE_2D, m_id);

        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RGBA,
            surface->w,
            surface->h,
            0,
            GL_RGBA,
            GL_UNSIGNED_BYTE,
            surface->pixels
        );

        glTexParameteri(
            GL_TEXTURE_2D,
            GL_TEXTURE_MIN_FILTER,
            GL_NEAREST
        );

        glTexParameteri(
            GL_TEXTURE_2D,
            GL_TEXTURE_MAG_FILTER,
            GL_NEAREST
        );

        m_width = surface->w;
        m_height = surface->h;

        SDL_FreeSurface(surface);

        glBindTexture(GL_TEXTURE_2D, 0);

        return m_id != 0;
    }

    void Texture::unload()
    {
        if (m_id != 0)
        {
            glDeleteTextures(1, &m_id);
            m_id = 0;
        }

        m_width = 0;
        m_height = 0;
    }

    bool Texture::is_loaded() const
    {
        return m_id != 0;
    }

    unsigned int Texture::get_id() const
    {
        return m_id;
    }

    int Texture::get_width() const
    {
        return m_width;
    }

    int Texture::get_height() const
    {
        return m_height;
    }
}
