#pragma once
#include <vector>
#include <cstdint>

namespace gdo::mod::features::physics::update {

class UpdateOptimizer {
public:
    static UpdateOptimizer& instance();
    void register_object(uint32_t id, bool isStatic);
    void mark_dirty(uint32_t id);
    std::vector<uint32_t> get_dirty_objects() const;
    void clear_dirty();

private:
    UpdateOptimizer() = default;
    std::vector<uint32_t> dirty_;
    std::vector<bool> isStatic_;
};

} // namespace gdo::mod::features::physics::update
