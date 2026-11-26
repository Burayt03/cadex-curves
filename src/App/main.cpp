#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <memory>
#include <random>
#include <vector>

#include "Curves/Circle.h"
#include "Curves/Curve.h"
#include "Curves/Helix.h"
#include "Curves/Html3DViewer.h"
#include "Curves/RandomCurves.h"
#include "Curves/SvgRenderer.h"

namespace {

constexpr double kPi = 3.1415926535897932384626433832795;
constexpr std::size_t kCurveCount = 8;

void PrintSample(std::size_t index, const curves::Curve& curve, double t) {
    const curves::CurveSample sample = curve.Evaluate(t);

    std::cout << "  [" << std::setw(2) << index << "] "
              << std::left << std::setw(8) << curve.TypeName()
              << "C(" << t << ") = " << sample.point
              << ",  C'(" << t << ") = " << sample.firstDerivative << '\n';
}


double SumRadii(const std::vector<std::shared_ptr<curves::Circle>>& circles) {
    double sum = 0.0;

#if defined(CURVES_USE_OPENMP)
    #pragma omp parallel for reduction(+:sum) schedule(static)
#endif
    for (std::ptrdiff_t i = 0; i < static_cast<std::ptrdiff_t>(circles.size()); ++i) {
        sum += circles[static_cast<std::size_t>(i)]->Radius();
    }

    return sum;
}

} 

int main() {
    std::cout << std::fixed << std::setprecision(4);

    const double t = kPi / 4.0;


    const std::vector<std::shared_ptr<curves::Curve>> allCurves =
        curves::CreateRandomCurves(kCurveCount);


    std::cout << "Random curves (" << allCurves.size() << "), evaluation at t = PI/4 = "
              << t << ":\n";
    for (std::size_t i = 0; i < allCurves.size(); ++i) {
        PrintSample(i + 1, *allCurves[i], t);
    }


    std::vector<std::shared_ptr<curves::Circle>> circles;
    circles.reserve(allCurves.size());
    for (const std::shared_ptr<curves::Curve>& curve : allCurves) {
        const std::shared_ptr<curves::Circle> circle =
            std::dynamic_pointer_cast<curves::Circle>(curve);
        if (circle) {
            circles.push_back(circle); 
        }
    }

    if (!circles.empty()) {
        const curves::Curve* sharedAddress = circles.front().get();
        assert(std::any_of(allCurves.begin(), allCurves.end(),
                           [sharedAddress](const std::shared_ptr<curves::Curve>& curve) {
                               return curve.get() == sharedAddress;
                           }));
    }


    std::sort(circles.begin(), circles.end(),
              [](const std::shared_ptr<curves::Circle>& lhs,
                 const std::shared_ptr<curves::Circle>& rhs) {
                  return lhs->Radius() < rhs->Radius();
              });

    std::cout << "\nCircles taken from the first container (shared, sorted by radius):\n";
    for (std::size_t i = 0; i < circles.size(); ++i) {
        std::cout << "  [" << std::setw(2) << (i + 1) << "] radius = "
                  << circles[i]->Radius() << '\n';
    }


    std::cout << "\nTotal sum of circle radii: " << SumRadii(circles) << '\n';





    std::vector<curves::Vec3> offsets;
    {
        constexpr std::size_t kLayoutSamples = 180;
        std::vector<double> planarRadius(allCurves.size(), 0.0);

        for (std::size_t i = 0; i < allCurves.size(); ++i) {
            const double maxT =
                dynamic_cast<curves::Helix*>(allCurves[i].get()) ? 6.0 * kPi : 2.0 * kPi;
            for (std::size_t j = 0; j <= kLayoutSamples; ++j) {
                const curves::Vec3 p =
                    allCurves[i]->Evaluate(maxT * static_cast<double>(j) / kLayoutSamples).point;
                planarRadius[i] = std::max(
                    planarRadius[i],
                    std::hypot(p.x, p.y) * curves::kViewerDisplayScale);
            }
        }

        offsets.reserve(allCurves.size());
        if (allCurves.size() == 1) {
            offsets.push_back(curves::Vec3());
        } else if (allCurves.size() > 1) {
            double maxAdjacent = 0.0;
            for (std::size_t i = 0; i < allCurves.size(); ++i) {
                maxAdjacent = std::max(maxAdjacent,
                                       planarRadius[i] + planarRadius[(i + 1) % allCurves.size()]);
            }

            const double margin = 1.5;
            const double sinHalfStep = std::sin(kPi / static_cast<double>(allCurves.size()));
            double ringRadius = (maxAdjacent + margin) / (2.0 * sinHalfStep);
            ringRadius = std::max(ringRadius,
                                  *std::max_element(planarRadius.begin(), planarRadius.end())
                                      + margin + 1.0);

            std::mt19937 generator(std::random_device{}());
            std::uniform_real_distribution<double> startAngleDistribution(0.0, 2.0 * kPi);
            const double startAngle = startAngleDistribution(generator);

            for (std::size_t i = 0; i < allCurves.size(); ++i) {
                const double angle = startAngle + 2.0 * kPi * static_cast<double>(i)
                                     / static_cast<double>(allCurves.size());
                offsets.push_back(curves::Vec3(ringRadius * std::cos(angle),
                                               ringRadius * std::sin(angle), 0.0));
            }
        }
    }

    try {
        curves::WriteCurvesSvg(allCurves, "curves.svg");
        std::cout << "SVG visualization written to curves.svg\n";
        curves::WriteCurves3DHtml(allCurves, offsets, "curves3d.html");
        std::cout << "Interactive 3D viewer written to curves3d.html\n";
    } catch (const std::exception& error) {
        std::cerr << "Failed to write visualization: " << error.what() << '\n';
    }

    return 0;
}
