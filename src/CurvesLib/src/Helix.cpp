#include "Curves/Helix.h"

#include <cmath>

#include "Validation.h"

namespace {

constexpr double kTwoPi = 6.283185307179586476925286766559;

} 

namespace curves {

Helix::Helix(double radius, double step) : radius_(radius), step_(step) {
    detail::RequireFinitePositive(radius_, "Helix radius");
    detail::RequireFinitePositive(step_, "Helix step");
}

CurveSample Helix::Evaluate(double t) const {
    const double c = std::cos(t);
    const double s = std::sin(t);
    const double heightPerRadian = step_ / kTwoPi;



    return CurveSample{{radius_ * c, radius_ * s, heightPerRadian * t},
                       {-radius_ * s, radius_ * c, heightPerRadian}};
}

} 
