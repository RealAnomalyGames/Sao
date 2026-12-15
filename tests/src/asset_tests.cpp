#include <sao/assets/asset_manager.hpp>

extern void test_result(const char*, bool);

void run_asset_tests() {
    sao::AssetManager assets;

    test_result(
        "Asset manager starts empty",
        assets.get_texture_count() == 0
    );

    test_result(
        "Missing texture returns null",
        assets.get_texture("missing_texture.bmp") == nullptr
    );

    test_result(
        "Missing texture is not cached",
        !assets.has_texture("missing_texture.bmp")
    );

    test_result(
        "Empty texture path is rejected",
        assets.load_texture("") == nullptr
    );

    test_result(
        "Missing texture cannot be loaded",
        assets.load_texture("missing_texture.bmp") == nullptr
    );

    test_result(
        "Failed texture load is not cached",
        assets.get_texture_count() == 0
    );

    test_result(
        "Unloading nonexistent texture fails",
        !assets.unload_texture("missing_texture.bmp")
    );

    assets.clear();

    test_result(
        "Clearing empty asset manager succeeds",
        assets.get_texture_count() == 0
    );

    test_result(
        "BMP texture extension is supported",
        assets.is_supported_texture("resources/test.bmp")
    );

    test_result(
        "PNG texture extension is supported",
        assets.is_supported_texture("resources/test.png")
    );

    test_result(
        "Unsupported texture extension is rejected",
        !assets.is_supported_texture("resources/test.jpg")
    );

    test_result(
        "Missing asset inspection reports nonexistent file",
        !assets.inspect_asset("missing.png").exists
    );
}
