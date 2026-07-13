#pragma once
#include "integrator.hpp"

namespace nbody {

// Symplectic Velocity Verlet (2nd order). Bounded energy error — no secular drift.
class VelocityVerlet : public Integrator {
public:
    void step(std::vector<Body>& bodies, double dt) override;

private:
    static std::vector<Vec3> accelerations(const std::vector<Body>& bodies);
};

} // namespace nbody
