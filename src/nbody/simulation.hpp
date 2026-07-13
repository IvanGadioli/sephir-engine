#pragma once
#include <memory>
#include <vector>
#include "body.hpp"
#include "integrator.hpp"

namespace nbody {

class Simulation {
public:
    explicit Simulation(std::unique_ptr<Integrator> integrator);

    void add_body(const Body& body);
    void step(double dt);

    double kinetic_energy()   const;
    double potential_energy() const;
    double total_energy()     const;

    const std::vector<Body>& bodies() const { return bodies_; }

private:
    std::vector<Body>            bodies_;
    std::unique_ptr<Integrator>  integrator_;
};

} // namespace nbody
