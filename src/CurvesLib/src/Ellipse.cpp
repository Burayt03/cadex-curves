#include "Curves/Ellipse.h"

#include <cmath>

#include "Validation.h"

namespace curves {

Ellipse::Ellipse(double radiusX, double radiusY)
    : radiusX_(radiusX), radiusY_(radiusY) {
    detail::RequireFinitePositive(radiusX_, "Ellipse radius X");
    detail::RequireFinitePositive(radiusY_, "Ellipse radius Y");
}

CurveSample Ellipse::Evaluate(double t) const {
    const double c = std::cos(t);
    const double s = std::sin(t);


    return CurveSample{{radiusX_ * c, radiusY_ * s, 0.0},
                       {-radiusX_ * s, radiusY_ * c, 0.0}};
}

} 
