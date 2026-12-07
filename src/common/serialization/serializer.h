#pragma once
#include <string>
#include <vector>
#include <map>

namespace gdo::common {

class Serializer {
public:
    static std::string to_json(const std::map<std::string, std::string>& data);
    static std::map<std::string, std::string> from_json(const std::string& json);
    static std::vector<uint8_t> to_binary(const std::string& data);
    static std::string from_binary(const std::vector<uint8_t>& data);
};

} // namespace gdo::common
