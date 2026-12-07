#include <iostream>
#include <cassert>
#include "core/optimizer/optimizer_pass.h"

int main() {
    gdo::core::optimizer::OptimizerPipeline pipeline;
    gdo::core::optimizer::OptimizationPass pass{"test", "test pass", []() { return true; }, 1, true};
    pipeline.add_pass(pass);
    assert(pipeline.list_passes().size() == 1);
    assert(pipeline.run_all());
    std::cout << "test_optimizer: PASSED\n";
    return 0;
}
