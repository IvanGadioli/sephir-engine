#pragma once
#include <vector>
#include "body.hpp"

namespace nbody {

// Swappable integrator interface — target: Wisdom-Holman (ADR-001)
class Integrator {
public:
    virtual ~Integrator() = default;
    virtual void step(std::vector<Body>& bodies, double dt) = 0;
};

} // namespace nbody
