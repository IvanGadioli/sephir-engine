// Energy conservation test — Sun-Earth analog, 2-body circular orbit
//
// Canonical units: AU (distance), yr (time), M_sun (mass), G = 4π²
//   Orbital period T = 1 yr for a = 1 AU, M_sun = 1
//   Circular velocity v_c = 2π AU/yr
//
// Pass criterion: |ΔE/E₀| < 1e-6 after 100 orbital periods (dt = 1e-3 yr,
// 100 000 steps). Velocity Verlet is symplectic, so energy oscillates
// but does not drift secularly — this criterion tests for absence of drift.

#include <cassert>
#include <cmath>
#include <cstdio>
#include <memory>

#include "nbody/constants.hpp"
#include "nbody/simulation.hpp"
#include "nbody/velocity_verlet.hpp"

int main() {
    using namespace nbody;

    constexpr double M_SUN   = 1.0;
    constexpr double M_EARTH = 3.003e-6; // solar masses
    constexpr double A       = 1.0;      // AU
    constexpr double V_CIRC  = 2.0 * PI; // AU/yr  (sqrt(G * M_sun / a))

    // Center-of-mass frame: total momentum = 0
    // Sun recoil is tiny but included for correctness
    const double v_sun_y   = -M_EARTH / M_SUN * V_CIRC;
    const double v_earth_y =  V_CIRC;

    Simulation sim(std::make_unique<VelocityVerlet>());
    sim.add_body({M_SUN,   {0.0, 0.0, 0.0}, {0.0, v_sun_y,   0.0}});
    sim.add_body({M_EARTH, {A,   0.0, 0.0}, {0.0, v_earth_y, 0.0}});

    constexpr double DT        = 1e-3;  // yr
    constexpr double N_PERIODS = 100.0;
    constexpr int    N_STEPS   = static_cast<int>(N_PERIODS / DT);
    constexpr double TOLERANCE = 1e-6;

    const double E0 = sim.total_energy();
    std::printf("Initial energy : %+.10f AU² M_sun yr⁻²\n", E0);

    for (int i = 0; i < N_STEPS; ++i)
        sim.step(DT);

    const double Ef        = sim.total_energy();
    const double rel_drift = std::abs((Ef - E0) / E0);

    std::printf("Final energy   : %+.10f AU² M_sun yr⁻²\n", Ef);
    std::printf("Relative drift : %.3e  (tolerance %.0e)\n", rel_drift, TOLERANCE);

    if (rel_drift >= TOLERANCE) {
        std::fprintf(stderr, "FAIL: energy drift %.3e exceeds tolerance %.0e\n",
                     rel_drift, TOLERANCE);
        return 1;
    }

    std::printf("PASS\n");
    return 0;
}
