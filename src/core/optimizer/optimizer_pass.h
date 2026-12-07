#pragma once
#include <string>
#include <vector>
#include <functional>

namespace gdo::core::optimizer {

struct OptimizationPass {
    std::string name;
    std::string description;
    std::function<bool()> apply;
    int priority = 0;
    bool enabled = true;
};

class OptimizerPipeline {
public:
    void add_pass(const OptimizationPass& pass);
    void remove_pass(const std::string& name);
    bool run_all();
    bool run_pass(const std::string& name);
    std::vector<std::string> list_passes() const;

private:
    std::vector<OptimizationPass> passes_;
};

} // namespace gdo::core::optimizer
