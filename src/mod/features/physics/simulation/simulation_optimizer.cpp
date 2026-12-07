#include "simulation_optimizer.h"

namespace gdo::mod::features::physics::simulation {

SimulationOptimizer& SimulationOptimizer::instance() {
    static SimulationOptimizer instance;
    return instance;
}

void SimulationOptimizer::set_fixed_timestep(float dt) { fixedDt_ = dt; }
float SimulationOptimizer::get_fixed_timestep() const { return fixedDt_; }
void SimulationOptimizer::enable_interpolation(bool enable) { interpolation_ = enable; }
bool SimulationOptimizer::is_interpolation_enabled() const { return interpolation_; }

} // namespace gdo::mod::features::physics::simulation
