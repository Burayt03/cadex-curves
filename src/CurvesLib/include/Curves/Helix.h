#ifndef CURVES_HELIX_H
#define CURVES_HELIX_H

#include "Curves/Curve.h"

namespace curves {



class CURVES_API Helix final : public Curve {
public:

    Helix(double radius, double step);

    double Radius() const noexcept { return radius_; }
    double Step() const noexcept { return step_; }

    CurveSample Evaluate(double t) const override;
    const char* TypeName() const noexcept override { return "Helix"; }

private:
    double radius_;
    double step_;
};

} 

#endif 
