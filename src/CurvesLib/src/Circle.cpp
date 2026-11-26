#include "Curves/Circle.h"

#include <cmath>

#include "Validation.h"

namespace curves {

Circle::Circle(double radius) : radius_(radius) {
    detail::RequireFinitePositive(radius_, "Circle radius");
}

CurveSample Circle::Evaluate(double t) const {
    const double c = std::cos(t);
    const double s = std::sin(t);


    return CurveSample{{radius_ * c, radius_ * s, 0.0},
                       {-radius_ * s, radius_ * c, 0.0}};
}

} 
