#ifndef CURVES_RANDOM_CURVES_H
#define CURVES_RANDOM_CURVES_H

#include <cstddef>
#include <memory>
#include <vector>

#include "Curves/CurvesApi.h"

namespace curves {

class Curve;



CURVES_API std::vector<std::shared_ptr<Curve>> CreateRandomCurves(std::size_t count);


CURVES_API std::vector<std::shared_ptr<Curve>> CreateRandomCurves(std::size_t count,
                                                                 unsigned int seed);

} 

#endif 
