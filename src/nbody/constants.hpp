#pragma once

namespace nbody {
    // G in canonical units: AU³ / (yr² · M_sun)
    // Kepler's third law in these units gives G = 4π²
    constexpr double PI = 3.14159265358979323846;
    constexpr double G  = 4.0 * PI * PI;
}
