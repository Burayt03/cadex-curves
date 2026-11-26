#ifndef CURVES_VALIDATION_H
#define CURVES_VALIDATION_H

#include <cmath>
#include <stdexcept>
#include <string>

namespace curves {
namespace detail {

inline void RequireFinitePositive(double value, const char* name) {
    if (!std::isfinite(value) || value <= 0.0) {
        throw std::invalid_argument(std::string(name) +
                                    " must be a finite positive number");
    }
}

} 
} 

#endif 
