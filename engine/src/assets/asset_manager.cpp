#include <sao/assets/asset_manager.hpp>

#include <algorithm>
#include <cctype>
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
    auto absolute_path = std::filesystem::absolute(file_path, error);

    if (!error) {
        file_path = absolute_path;
    }

    return file_path.lexically_normal().generic_string();
}

AssetInfo AssetManager::inspect_asset(const std::string& path) const {
    AssetInfo info;

    if (path.empty()) {
        return info;
    }

    info.path = normalize_path(path);

    std::error_code error;

    info.exists = std::filesystem::is_regular_file(info.path, error);

    if (error || !info.exists) {
        return info;
    }

    info.file_size = std::filesystem::file_size(info.path, error);

    if (error) {
        info.file_size = 0;
    }

    std::string extension =
        std::filesystem::path(info.path).extension().string();

    std::transform(
        extension.begin(),
        extension.end(),
        extension.begin(),
        [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        }
    );

    if (extension == ".bmp" || extension == ".png") {
        info.type = AssetType::Texture;
        info.supported = true;
    }

    return info;
}

bool AssetManager::is_supported_texture(
    const std::string& path
) const {
    AssetInfo info = inspect_asset(path);

    return info.exists &&
           info.supported &&
           info.type == AssetType::Texture;
}

Texture* AssetManager::import_texture(const std::string& path) {
    return load_texture(path);
}

Texture* AssetManager::load_texture(const std::string& path) {
    if (!is_supported_texture(path)) {
        return nullptr;
    }

    const std::string key = normalize_path(path);

    auto existing = m_textures.find(key);

    if (existing != m_textures.end()) {
        return existing->second.get();
    }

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
