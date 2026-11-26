#ifndef CURVES_ELLIPSE_H
#define CURVES_ELLIPSE_H

#include "Curves/Curve.h"

namespace curves {


class CURVES_API Ellipse final : public Curve {
public:

    Ellipse(double radiusX, double radiusY);

    double RadiusX() const noexcept { return radiusX_; }
    double RadiusY() const noexcept { return radiusY_; }

    CurveSample Evaluate(double t) const override;
    const char* TypeName() const noexcept override { return "Ellipse"; }

private:
    double radiusX_;
    double radiusY_;
};

} 

#endif 
