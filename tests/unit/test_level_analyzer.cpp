#include <iostream>
#include <cassert>
#include "core/analysis/level_analyzer.h"

int main() {
    gdo::core::analysis::LevelObject obj{1, 100.0, 200.0, 0, 1, 1, 0, 0, 0};
    std::vector<gdo::core::analysis::LevelObject> objects = {obj, obj};
    auto result = gdo::core::analysis::LevelAnalyzer::analyze(objects);
    assert(result.totalObjects == 2);
    assert(result.duplicateIndices.size() == 1);
    std::cout << "test_level_analyzer: PASSED\n";
    return 0;
}
