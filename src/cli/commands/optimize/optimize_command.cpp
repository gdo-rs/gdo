#include "optimize_command.h"
#include "common/logging/logger.h"
#include "common/utils/string_utils.h"
#include "core/analysis/gmd_parser.h"
#include "core/analysis/level_analyzer.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <set>
#include <algorithm>

namespace gdo::cli::commands::optimize {

std::string OptimizeCommand::read_file(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file: " << path << std::endl;
        return "";
    }
    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

void OptimizeCommand::write_file(const std::string& path, const std::string& data) {
    std::ofstream file(path);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot write file: " << path << std::endl;
        return;
    }
    file << data;
    file.close();
}

int OptimizeCommand::execute(const std::map<std::string, std::string>& options) {
    auto it = options.find("input");
    if (it == options.end()) {
        std::cerr << "Error: --input required\n";
        return 1;
    }
    std::string input = it->second;
    std::string output = "optimized.gmd";
    auto oit = options.find("output");
    if (oit != options.end()) output = oit->second;

    std::cout << "Reading level file: " << input << std::endl;
    std::string data = read_file(input);
    if (data.empty()) {
        std::cerr << "Error: Empty or unreadable file\n";
        return 1;
    }

    // Parse level
    auto level = gdo::core::analysis::GMDParser::parse(data);
    if (!level.isValid) {
        std::cerr << "Error: Invalid level file\n";
        return 1;
    }

    std::cout << "Level: " << level.name << std::endl;
    std::cout << "Objects: " << level.objects.size() << std::endl;

    // Analyze
    std::vector<gdo::core::analysis::LevelObject> objs;
    for (const auto& o : level.objects) {
        gdo::core::analysis::LevelObject lo;
        lo.id = o.id; lo.x = o.x; lo.y = o.y;
        lo.rotation = o.rotation; lo.scaleX = o.scaleX; lo.scaleY = o.scaleY;
        lo.zOrder = o.zOrder; lo.groupId = o.groupId; lo.colorId = o.colorId;
        objs.push_back(lo);
    }
    auto analysis = gdo::core::analysis::LevelAnalyzer::analyze(objs);
    std::cout << "Unique types: " << analysis.uniqueObjectTypes << std::endl;
    std::cout << "Duplicates found: " << analysis.duplicateIndices.size() << std::endl;
    std::cout << "Unused groups: " << analysis.unusedGroups.size() << std::endl;
    std::cout << "Optimization potential: " << analysis.optimizationPotential << "%" << std::endl;

    // Remove duplicates
    std::set<std::pair<int64_t, int64_t>> seen;
    std::vector<gdo::core::analysis::GMDObject> optimized;
    size_t removed = 0;
    for (const auto& obj : level.objects) {
        auto key = std::make_pair(static_cast<int64_t>(obj.x * 1000), static_cast<int64_t>(obj.y * 1000));
        if (seen.insert(key).second) {
            optimized.push_back(obj);
        } else {
            ++removed;
        }
    }
    // Remove zero-scale objects
    size_t before = optimized.size();
    optimized.erase(std::remove_if(optimized.begin(), optimized.end(),
        [](const gdo::core::analysis::GMDObject& o) { return o.scaleX == 0.0 || o.scaleY == 0.0; }),
        optimized.end());
    removed += before - optimized.size();

    level.objects = optimized;

    // Serialize
    std::string result = gdo::core::analysis::GMDParser::serialize(level);
    write_file(output, result);

    std::cout << "Removed " << removed << " objects" << std::endl;
    std::cout << "Optimized objects: " << level.objects.size() << std::endl;
    std::cout << "Writing optimized file: " << output << std::endl;
    std::cout << "Optimization complete!\n";
    return 0;
}

} // namespace gdo::cli::commands::optimize
