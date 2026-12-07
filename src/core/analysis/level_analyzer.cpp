#include "level_analyzer.h"
#include <set>
#include <unordered_set>

namespace gdo::core::analysis {

LevelAnalysis LevelAnalyzer::analyze(const std::vector<LevelObject>& objects) {
    LevelAnalysis result{};
    result.totalObjects = objects.size();

    std::set<uint32_t> uniqueTypes;
    std::set<uint32_t> usedGroups;
    std::set<std::pair<int64_t, int64_t>> positions;

    for (size_t i = 0; i < objects.size(); ++i) {
        const auto& obj = objects[i];
        uniqueTypes.insert(obj.id);
        if (obj.groupId != 0) usedGroups.insert(obj.groupId);

        auto posKey = std::make_pair(
            static_cast<int64_t>(obj.x * 1000.0),
            static_cast<int64_t>(obj.y * 1000.0)
        );
        if (!positions.insert(posKey).second) {
            result.duplicateIndices.push_back(i);
        }
    }

    result.uniqueObjectTypes = uniqueTypes.size();

    // Find unused groups
    for (uint32_t g = 1; g <= 1000; ++g) {
        if (usedGroups.find(g) == usedGroups.end()) {
            result.unusedGroups.push_back(g);
        }
    }

    if (!objects.empty()) {
        result.optimizationPotential = (result.duplicateIndices.size() * 100.0) / objects.size();
    }
    result.estimatedSizeReduction = result.duplicateIndices.size() * 64;

    return result;
}

} // namespace gdo::core::analysis
