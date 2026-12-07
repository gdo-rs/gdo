#pragma once
#include <string>
#include <vector>
#include <map>
#include <cstdint>

namespace gdo::core::analysis {

struct GMDObject {
    uint32_t id;
    double x, y;
    double rotation;
    double scaleX, scaleY;
    int32_t zOrder;
    uint32_t groupId;
    uint32_t colorId;
    std::map<std::string, std::string> properties;
};

struct GMDLevel {
    std::string name;
    std::string description;
    std::string creator;
    std::vector<GMDObject> objects;
    std::map<std::string, std::string> metadata;
    uint32_t version;
    bool isValid;
};

class GMDParser {
public:
    static GMDLevel parse(const std::string& data);
    static std::string serialize(const GMDLevel& level);
    static bool validate(const GMDLevel& level);
    static GMDLevel create_empty();
};

} // namespace gdo::core::analysis
