#ifndef CURVES_HTML_3D_VIEWER_H
#define CURVES_HTML_3D_VIEWER_H

#include <memory>
#include <string>
#include <vector>

#include "Curves/Curve.h"
#include "Curves/CurvesApi.h"

namespace curves {



constexpr double kViewerDisplayScale = 0.55;




CURVES_API void WriteCurves3DHtml(const std::vector<std::shared_ptr<Curve>>& allCurves,
                                  const std::vector<Vec3>& offsets,
                                  const std::string& filePath);

} 

#endif 
