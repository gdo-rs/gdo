#pragma once
#include <vector>
#include <cstdint>

namespace gdo::mod::features::physics::collision {

struct Collider {
    uint32_t id;
    float x, y, w, h;
    uint32_t group;
};

class CollisionOptimizer {
public:
    static CollisionOptimizer& instance();
    void add_collider(const Collider& c);
    std::vector<std::pair<uint32_t, uint32_t>> get_collision_pairs();
    void clear();

private:
    CollisionOptimizer() = default;
    std::vector<Collider> colliders_;
};

} // namespace gdo::mod::features::physics::collision
