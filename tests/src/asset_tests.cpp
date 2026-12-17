#include "asset_fixtures.hpp"

#include "sao/assets/asset_manager.hpp"

#include <filesystem>
#include <string>

// Defined by the existing test harness in engine_tests.cpp.
extern void test_result(const char* name, bool passed);

void run_asset_tests()
{
    const std::string fixture_dir = "sao_test_assets";

    const bool fixtures_created =
        sao::test::create_asset_fixtures(fixture_dir);

    test_result("Test images generated", fixtures_created);

    if (!fixtures_created)
    {
        return;
    }

    sao::AssetManager assets;

    const std::string bmp =
        (std::filesystem::path(fixture_dir) / "test.bmp").string();

    const std::string png =
        (std::filesystem::path(fixture_dir) / "test.png").string();

    test_result(
        "BMP file recognized",
        assets.is_supported_texture(bmp)
    );

    test_result(
        "PNG file recognized",
        assets.is_supported_texture(png)
    );

    test_result(
        "Missing texture rejected",
        assets.load_texture(
            (std::filesystem::path(fixture_dir) / "missing.png").string()
        ) == nullptr
    );

    // Actual texture loading requires an active OpenGL context.
    // These checks only verify asset identification here.

    assets.clear();

    test_result(
        "Asset manager clears textures",
        assets.get_texture_count() == 0
    );

    sao::test::remove_asset_fixtures(fixture_dir);
}
