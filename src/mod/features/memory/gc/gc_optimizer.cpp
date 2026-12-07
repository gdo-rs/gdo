#include "gc_optimizer.h"

namespace gdo::mod::features::memory::gc {

GCOptimizer& GCOptimizer::instance() {
    static GCOptimizer instance;
    return instance;
}

void GCOptimizer::collect() {}
void GCOptimizer::set_threshold(size_t bytes) { threshold_ = bytes; }
size_t GCOptimizer::get_threshold() const { return threshold_; }

} // namespace gdo::mod::features::memory::gc
