#include <cstdint>
#include "serializer.h"

namespace gdo::common {

std::string Serializer::to_json(const std::map<std::string, std::string>& data) {
    std::string result = "{";
    bool first = true;
    for (const auto& [k, v] : data) {
        if (!first) result += ",";
        result += """ + k + "":"" + v + """;
        first = false;
    }
    result += "}";
    return result;
}

std::map<std::string, std::string> Serializer::from_json(const std::string& json) {
    // Simplified parser
    std::map<std::string, std::string> result;
    (void)json;
    return result;
}

std::vector<uint8_t> Serializer::to_binary(const std::string& data) {
    return std::vector<uint8_t>(data.begin(), data.end());
}

std::string Serializer::from_binary(const std::vector<uint8_t>& data) {
    return std::string(data.begin(), data.end());
}

} // namespace gdo::common
