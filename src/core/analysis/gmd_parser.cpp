#include "gmd_parser.h"
#include "common/utils/string_utils.h"
#include "common/logging/logger.h"
#include <sstream>
#include <algorithm>

namespace gdo::core::analysis {

GMDLevel GMDParser::create_empty() {
    GMDLevel level;
    level.name = "Untitled";
    level.description = "";
    level.creator = "GDO";
    level.version = 1;
    level.isValid = true;
    return level;
}

GMDLevel GMDParser::parse(const std::string& data) {
    GMDLevel level = create_empty();
    
    if (data.empty()) {
        level.isValid = false;
        return level;
    }

    // Parse GMD format (simplified): key=value pairs separated by ;
    // Objects are encoded as comma-separated values within brackets
    
    std::vector<std::string> lines = gdo::common::utils::split(data, '\n');
    
    for (const auto& line : lines) {
        std::string trimmed = gdo::common::utils::trim(line);
        if (trimmed.empty()) continue;
        
        if (trimmed.find("name:") == 0) {
            level.name = trimmed.substr(5);
        } else if (trimmed.find("desc:") == 0) {
            level.description = trimmed.substr(5);
        } else if (trimmed.find("creator:") == 0) {
            level.creator = trimmed.substr(8);
        } else if (trimmed.find("obj:") == 0) {
            // Parse object: id,x,y,rot,scaleX,scaleY,z,group,color
            std::string objData = trimmed.substr(4);
            std::vector<std::string> parts = gdo::common::utils::split(objData, ',');
            
            if (parts.size() >= 9) {
                GMDObject obj;
                obj.id = std::stoul(parts[0]);
                obj.x = std::stod(parts[1]);
                obj.y = std::stod(parts[2]);
                obj.rotation = std::stod(parts[3]);
                obj.scaleX = std::stod(parts[4]);
                obj.scaleY = std::stod(parts[5]);
                obj.zOrder = std::stoi(parts[6]);
                obj.groupId = std::stoul(parts[7]);
                obj.colorId = std::stoul(parts[8]);
                level.objects.push_back(obj);
            }
        }
    }
    
    level.isValid = true;
    return level;
}

std::string GMDParser::serialize(const GMDLevel& level) {
    std::ostringstream ss;
    ss << "name:" << level.name << "\n";
    ss << "desc:" << level.description << "\n";
    ss << "creator:" << level.creator << "\n";
    ss << "version:" << level.version << "\n";
    
    for (const auto& obj : level.objects) {
        ss << "obj:" << obj.id << "," << obj.x << "," << obj.y << ","
           << obj.rotation << "," << obj.scaleX << "," << obj.scaleY << ","
           << obj.zOrder << "," << obj.groupId << "," << obj.colorId << "\n";
    }
    
    return ss.str();
}

bool GMDParser::validate(const GMDLevel& level) {
    if (!level.isValid) return false;
    if (level.name.empty()) return false;
    
    for (const auto& obj : level.objects) {
        if (obj.scaleX == 0.0 || obj.scaleY == 0.0) {
            GDO_LOG_WARN("Object has zero scale");
        }
    }
    
    return true;
}

} // namespace gdo::core::analysis
