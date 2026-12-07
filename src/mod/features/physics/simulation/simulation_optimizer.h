#pragma once

namespace gdo::mod::features::physics::simulation {

class SimulationOptimizer {
public:
    static SimulationOptimizer& instance();
    void set_fixed_timestep(float dt);
    float get_fixed_timestep() const;
    void enable_interpolation(bool enable);
    bool is_interpolation_enabled() const;

private:
    SimulationOptimizer() = default;
    float fixedDt_ = 1.0f / 240.0f;
    bool interpolation_ = true;
};

} // namespace gdo::mod::features::physics::simulation
