#include "asset_fixtures.hpp"

#include <SDL.h>
#include <SDL_image.h>

#include <filesystem>
#include <string>

namespace sao::test {

bool create_asset_fixtures(const std::string& directory) {
    std::filesystem::create_directories(directory);

    SDL_Surface* surface = SDL_CreateRGBSurfaceWithFormat(
        0, 32, 32, 32, SDL_PIXELFORMAT_RGBA32
    );

    if (!surface) {
        return false;
    }

    SDL_FillRect(
        surface,
        nullptr,
        SDL_MapRGBA(surface->format, 30, 100, 220, 255)
    );

    bool bmp_ok = SDL_SaveBMP(
        surface,
        (std::filesystem::path(directory) / "test.bmp").string().c_str()
    ) == 0;

    bool png_ok = IMG_SavePNG(
        surface,
        (std::filesystem::path(directory) / "test.png").string().c_str()
    ) == 0;

    SDL_FreeSurface(surface);

    return bmp_ok && png_ok;
}

void remove_asset_fixtures(const std::string& directory) {
    std::error_code error;
    std::filesystem::remove_all(directory, error);
}

}
