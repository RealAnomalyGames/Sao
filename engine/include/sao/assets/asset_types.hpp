#pragma once

#include <cstdint>
#include <string>

namespace sao {

enum class AssetType {
    Unknown,
    Texture
};

struct AssetInfo {
    std::string path;
    AssetType type = AssetType::Unknown;
    std::uint64_t file_size = 0;
    bool exists = false;
    bool supported = false;
};

}
