#include "update_optimizer.h"

namespace gdo::mod::features::physics::update {

UpdateOptimizer& UpdateOptimizer::instance() {
    static UpdateOptimizer instance;
    return instance;
}

void UpdateOptimizer::register_object(uint32_t id, bool isStatic) {
    if (id >= isStatic_.size()) isStatic_.resize(id + 1, false);
    isStatic_[id] = isStatic;
}

void UpdateOptimizer::mark_dirty(uint32_t id) {
    if (id < isStatic_.size() && !isStatic_[id]) {
        dirty_.push_back(id);
    }
}

std::vector<uint32_t> UpdateOptimizer::get_dirty_objects() const { return dirty_; }
void UpdateOptimizer::clear_dirty() { dirty_.clear(); }

} // namespace gdo::mod::features::physics::update
