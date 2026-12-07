#pragma once
#include <Geode/Geode.hpp>

namespace gdo::mod::settings {

void register_settings();
void on_setting_changed(const std::string& key);

} // namespace gdo::mod::settings
