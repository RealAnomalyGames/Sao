#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <unordered_map>

#include <sao/assets/asset_types.hpp>
#include <sao/graphics/texture.hpp>

namespace sao {

class AssetManager {
public:
    AssetManager();
    ~AssetManager();

    AssetManager(const AssetManager&) = delete;
    AssetManager& operator=(const AssetManager&) = delete;

    AssetInfo inspect_asset(const std::string& path) const;

    bool is_supported_texture(const std::string& path) const;

    Texture* import_texture(const std::string& path);
    Texture* load_texture(const std::string& path);

    Texture* get_texture(const std::string& path) const;

    bool has_texture(const std::string& path) const;
    bool unload_texture(const std::string& path);

    void clear();

    std::size_t get_texture_count() const;

private:
    std::string normalize_path(const std::string& path) const;

    std::unordered_map<std::string, std::unique_ptr<Texture>> m_textures;
};

}
