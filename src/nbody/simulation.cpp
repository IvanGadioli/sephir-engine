#include "simulation.hpp"
#include "constants.hpp"
#include <cmath>

namespace nbody {

Simulation::Simulation(std::unique_ptr<Integrator> integrator)
    : integrator_(std::move(integrator)) {}

void Simulation::add_body(const Body& body) { bodies_.push_back(body); }

void Simulation::step(double dt) { integrator_->step(bodies_, dt); }

double Simulation::kinetic_energy() const {
    double ke = 0.0;
    for (const auto& b : bodies_)
        ke += 0.5 * b.mass * b.vel.norm2();
    return ke;
}

double Simulation::potential_energy() const {
    double pe = 0.0;
    const std::size_t n = bodies_.size();
    for (std::size_t i = 0; i < n; ++i)
        for (std::size_t j = i + 1; j < n; ++j) {
            double r = (bodies_[j].pos - bodies_[i].pos).norm();
            pe -= G * bodies_[i].mass * bodies_[j].mass / r;
        }
    return pe;
}

double Simulation::total_energy() const {
    return kinetic_energy() + potential_energy();
}

} // namespace nbody
