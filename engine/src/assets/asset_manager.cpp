#include <sao/assets/asset_manager.hpp>

#include <filesystem>
#include <system_error>
#include <utility>

namespace sao {

AssetManager::AssetManager() = default;

AssetManager::~AssetManager() {
    clear();
}

std::string AssetManager::normalize_path(const std::string& path) const {
    std::filesystem::path file_path(path);

    std::error_code error;
    std::filesystem::path absolute_path =
        std::filesystem::absolute(file_path, error);

    if (!error) {
        file_path = absolute_path;
    }

    return file_path.lexically_normal().generic_string();
}

Texture* AssetManager::load_texture(const std::string& path) {
    if (path.empty()) {
        return nullptr;
    }

    const std::string key = normalize_path(path);

    // Return the cached texture if it is already loaded.
    auto existing = m_textures.find(key);

    if (existing != m_textures.end()) {
        return existing->second.get();
    }

    // Create and load a new texture.
    auto texture = std::make_unique<Texture>();

    if (!texture->load(key)) {
        return nullptr;
    }

    Texture* result = texture.get();

    m_textures.emplace(key, std::move(texture));

    return result;
}

Texture* AssetManager::get_texture(const std::string& path) const {
    if (path.empty()) {
        return nullptr;
    }

    const std::string key = normalize_path(path);

    auto existing = m_textures.find(key);

    if (existing == m_textures.end()) {
        return nullptr;
    }

    return existing->second.get();
}

bool AssetManager::has_texture(const std::string& path) const {
    return get_texture(path) != nullptr;
}

bool AssetManager::unload_texture(const std::string& path) {
    if (path.empty()) {
        return false;
    }

    const std::string key = normalize_path(path);

    auto existing = m_textures.find(key);

    if (existing == m_textures.end()) {
        return false;
    }

    m_textures.erase(existing);

    return true;
}

void AssetManager::clear() {
    m_textures.clear();
}

std::size_t AssetManager::get_texture_count() const {
    return m_textures.size();
}

}
