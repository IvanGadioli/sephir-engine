#include "velocity_verlet.hpp"
#include "constants.hpp"
#include <cmath>

namespace nbody {

std::vector<Vec3> VelocityVerlet::accelerations(const std::vector<Body>& bodies) {
    const std::size_t n = bodies.size();
    std::vector<Vec3> acc(n);

    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = i + 1; j < n; ++j) {
            Vec3 dr = bodies[j].pos - bodies[i].pos;
            double r2 = dr.norm2();
            double r  = std::sqrt(r2);
            double f  = G / (r2 * r); // G / r³
            acc[i] += dr * (f * bodies[j].mass);
            acc[j] -= dr * (f * bodies[i].mass);
        }
    }
    return acc;
}

// Standard Velocity Verlet:
//   x(n+1) = x(n) + v(n)*dt + 0.5*a(n)*dt²
//   a(n+1) = f(x(n+1)) / m
//   v(n+1) = v(n) + 0.5*(a(n) + a(n+1))*dt
void VelocityVerlet::step(std::vector<Body>& bodies, double dt) {
    const std::size_t n = bodies.size();
    const auto acc0 = accelerations(bodies);

    for (std::size_t i = 0; i < n; ++i)
        bodies[i].pos += bodies[i].vel * dt + acc0[i] * (0.5 * dt * dt);

    const auto acc1 = accelerations(bodies);

    for (std::size_t i = 0; i < n; ++i)
        bodies[i].vel += (acc0[i] + acc1[i]) * (0.5 * dt);
}

} // namespace nbody
