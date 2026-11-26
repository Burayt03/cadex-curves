#ifndef CURVES_CURVE_H
#define CURVES_CURVE_H

#include <ostream>

#include "Curves/CurvesApi.h"

namespace curves {



struct Vec3 {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;

    Vec3() = default;
    Vec3(double xx, double yy, double zz) noexcept : x(xx), y(yy), z(zz) {}
};

using Point3 = Vec3;

inline Vec3 operator+(const Vec3& a, const Vec3& b) noexcept {
    return Vec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline Vec3 operator-(const Vec3& a, const Vec3& b) noexcept {
    return Vec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline Vec3 operator*(const Vec3& v, double scale) noexcept {
    return Vec3(v.x * scale, v.y * scale, v.z * scale);
}

inline Vec3 operator*(double scale, const Vec3& v) noexcept {
    return v * scale;
}

inline std::ostream& operator<<(std::ostream& os, const Vec3& v) {
    return os << '(' << v.x << ", " << v.y << ", " << v.z << ')';
}


struct CurveSample {
    Point3 point;
    Vec3 firstDerivative;
};



class CURVES_API Curve {
public:
    virtual ~Curve() = default;


    virtual CurveSample Evaluate(double t) const = 0;


    virtual const char* TypeName() const noexcept = 0;
};

} 

#endif 
