#pragma once
#include <string>
#include <map>
#include <variant>

namespace gdo::common {

class Config {
public:
    static Config& instance();

    void load(const std::string& path);
    void save(const std::string& path) const;

    template<typename T>
    T get(const std::string& key, T default_value = T{}) const;

    template<typename T>
    void set(const std::string& key, T value);

private:
    Config() = default;
    std::map<std::string, std::variant<int, float, bool, std::string>> values_;
};

} // namespace gdo::common
