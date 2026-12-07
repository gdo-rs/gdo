#include "optimizer_pass.h"
#include <algorithm>

namespace gdo::core::optimizer {

void OptimizerPipeline::add_pass(const OptimizationPass& pass) {
    passes_.push_back(pass);
    std::sort(passes_.begin(), passes_.end(),
        [](const OptimizationPass& a, const OptimizationPass& b) {
            return a.priority > b.priority;
        });
}

void OptimizerPipeline::remove_pass(const std::string& name) {
    passes_.erase(
        std::remove_if(passes_.begin(), passes_.end(),
            [&name](const OptimizationPass& p) { return p.name == name; }),
        passes_.end()
    );
}

bool OptimizerPipeline::run_all() {
    bool all_ok = true;
    for (const auto& pass : passes_) {
        if (pass.enabled && pass.apply) {
            if (!pass.apply()) all_ok = false;
        }
    }
    return all_ok;
}

bool OptimizerPipeline::run_pass(const std::string& name) {
    for (const auto& pass : passes_) {
        if (pass.name == name && pass.enabled && pass.apply) {
            return pass.apply();
        }
    }
    return false;
}

std::vector<std::string> OptimizerPipeline::list_passes() const {
    std::vector<std::string> names;
    for (const auto& p : passes_) names.push_back(p.name);
    return names;
}

} // namespace gdo::core::optimizer
