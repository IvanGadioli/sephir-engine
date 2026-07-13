#pragma once
#include "vec3.hpp"

namespace nbody {

struct Body {
    double mass{};
    Vec3   pos{};
    Vec3   vel{};
};

} // namespace nbody
