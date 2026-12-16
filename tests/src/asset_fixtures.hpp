#pragma once

#include <string>

namespace sao::test {

bool create_asset_fixtures(const std::string& directory);
void remove_asset_fixtures(const std::string& directory);

}
