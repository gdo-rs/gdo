#pragma once

namespace gdo::mod::features::memory::gc {

class GCOptimizer {
public:
    static GCOptimizer& instance();
    void collect();
    void set_threshold(size_t bytes);
    size_t get_threshold() const;

private:
    GCOptimizer() = default;
    size_t threshold_ = 64 * 1024 * 1024; // 64MB
};

} // namespace gdo::mod::features::memory::gc
