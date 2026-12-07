#pragma once
#include <vector>
#include <string>
#include <map>
#include <cstdint>

namespace gdo::core::analysis {

struct LevelObject {
    uint32_t id;
    double x, y;
    double rotation;
    double scaleX, scaleY;
    int32_t zOrder;
    uint32_t groupId;
    uint32_t colorId;
};

struct LevelAnalysis {
    size_t totalObjects;
    size_t uniqueObjectTypes;
    std::vector<uint32_t> unusedGroups;
    std::vector<size_t> duplicateIndices;
    double optimizationPotential;
    size_t estimatedSizeReduction;
};

class LevelAnalyzer {
public:
    static LevelAnalysis analyze(const std::vector<LevelObject>& objects);
};

} // namespace gdo::core::analysis
