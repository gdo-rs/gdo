#include "collision_optimizer.h"
#include <unordered_map>

namespace gdo::mod::features::physics::collision {

CollisionOptimizer& CollisionOptimizer::instance() {
    static CollisionOptimizer instance;
    return instance;
}

void CollisionOptimizer::add_collider(const Collider& c) { colliders_.push_back(c); }

std::vector<std::pair<uint32_t, uint32_t>> CollisionOptimizer::get_collision_pairs() {
    std::vector<std::pair<uint32_t, uint32_t>> pairs;
    // Broad-phase: group by collision group
    std::unordered_map<uint32_t, std::vector<size_t>> groups;
    for (size_t i = 0; i < colliders_.size(); ++i) {
        groups[colliders_[i].group].push_back(i);
    }
    for (const auto& [g, indices] : groups) {
        (void)g;
        for (size_t i = 0; i < indices.size(); ++i) {
            for (size_t j = i + 1; j < indices.size(); ++j) {
                pairs.push_back({colliders_[indices[i]].id, colliders_[indices[j]].id});
            }
        }
    }
    return pairs;
}

void CollisionOptimizer::clear() { colliders_.clear(); }

} // namespace gdo::mod::features::physics::collision
