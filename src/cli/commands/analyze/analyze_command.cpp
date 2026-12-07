#include "analyze_command.h"
#include "common/logging/logger.h"
#include "common/utils/string_utils.h"
#include "core/analysis/gmd_parser.h"
#include "core/analysis/level_analyzer.h"
#include <iostream>
#include <fstream>
#include <sstream>

namespace gdo::cli::commands::analyze {

static std::string read_file(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) return "";
    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

int AnalyzeCommand::execute(const std::map<std::string, std::string>& options) {
    auto it = options.find("input");
    if (it == options.end()) {
        std::cerr << "Error: --input required\n";
        return 1;
    }

    std::string data = read_file(it->second);
    if (data.empty()) {
        std::cerr << "Error: Empty or unreadable file\n";
        return 1;
    }

    auto level = gdo::core::analysis::GMDParser::parse(data);
    if (!level.isValid) {
        std::cerr << "Error: Invalid level file\n";
        return 1;
    }

    std::vector<gdo::core::analysis::LevelObject> objs;
    for (const auto& o : level.objects) {
        gdo::core::analysis::LevelObject lo;
        lo.id = o.id; lo.x = o.x; lo.y = o.y;
        lo.rotation = o.rotation; lo.scaleX = o.scaleX; lo.scaleY = o.scaleY;
        lo.zOrder = o.zOrder; lo.groupId = o.groupId; lo.colorId = o.colorId;
        objs.push_back(lo);
    }

    auto analysis = gdo::core::analysis::LevelAnalyzer::analyze(objs);

    std::cout << "=== Level Analysis ===" << std::endl;
    std::cout << "Name: " << level.name << std::endl;
    std::cout << "Creator: " << level.creator << std::endl;
    std::cout << "Total objects: " << analysis.totalObjects << std::endl;
    std::cout << "Unique types: " << analysis.uniqueObjectTypes << std::endl;
    std::cout << "Duplicate objects: " << analysis.duplicateIndices.size() << std::endl;
    std::cout << "Unused groups: " << analysis.unusedGroups.size() << std::endl;
    std::cout << "Optimization potential: " << analysis.optimizationPotential << "%" << std::endl;
    std::cout << "Estimated size reduction: " << analysis.estimatedSizeReduction << " bytes" << std::endl;

    return 0;
}

} // namespace gdo::cli::commands::analyze
