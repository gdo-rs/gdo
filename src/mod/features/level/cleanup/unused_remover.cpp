#include "unused_remover.h"
#include <set>

namespace gdo::mod::features::level::cleanup {

UnusedRemover& UnusedRemover::instance() {
    static UnusedRemover instance;
    return instance;
}

std::vector<uint32_t> UnusedRemover::find_unused_groups(const std::vector<uint32_t>& usedGroups) {
    std::set<uint32_t> used(usedGroups.begin(), usedGroups.end());
    std::vector<uint32_t> unused;
    for (uint32_t g = 1; g <= 1000; ++g) {
        if (used.find(g) == used.end()) unused.push_back(g);
    }
    return unused;
}

size_t UnusedRemover::remove_unused_objects(std::vector<uint32_t>& objectIds) {
    // Placeholder
    return 0;
}

} // namespace gdo::mod::features::level::cleanup
