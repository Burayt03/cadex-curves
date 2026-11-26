#ifndef CURVES_CIRCLE_H
#define CURVES_CIRCLE_H

#include "Curves/Curve.h"

namespace curves {


class CURVES_API Circle final : public Curve {
public:

    explicit Circle(double radius);

    double Radius() const noexcept { return radius_; }

    CurveSample Evaluate(double t) const override;
    const char* TypeName() const noexcept override { return "Circle"; }

private:
    double radius_;
};

} 

#endif 
