#include "asset_fixtures.hpp"

#include <filesystem>

void run_asset_tests() {
    const std::string fixture_dir = "sao_test_assets";

    const bool fixtures_created =
        sao::test::create_asset_fixtures(fixture_dir);

    test_result("Test images generated", fixtures_created);

    if (!fixtures_created) {
        return;
    }

    sao::AssetManager assets;

    const std::string bmp =
        (std::filesystem::path(fixture_dir) / "test.bmp").string();

    const std::string png =
        (std::filesystem::path(fixture_dir) / "test.png").string();

    test_result("BMP file recognized", assets.is_supported_texture(bmp));
    test_result("PNG file recognized", assets.is_supported_texture(png));

    test_result("BMP texture loads", assets.load_texture(bmp) != nullptr);
    test_result("PNG texture loads", assets.load_texture(png) != nullptr);

    test_result("Both textures cached", assets.get_texture_count() == 2);

    assets.clear();

    test_result("Asset manager clears textures",
        assets.get_texture_count() == 0);

    sao::test::remove_asset_fixtures(fixture_dir);
}
