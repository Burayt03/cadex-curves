#ifndef CURVES_SVG_RENDERER_H
#define CURVES_SVG_RENDERER_H

#include <memory>
#include <string>
#include <vector>

#include "Curves/CurvesApi.h"

namespace curves {

class Curve;




CURVES_API void WriteCurvesSvg(const std::vector<std::shared_ptr<Curve>>& curves,
                               const std::string& filePath);

} 

#endif 
