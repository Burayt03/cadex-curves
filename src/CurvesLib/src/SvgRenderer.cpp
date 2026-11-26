#include "Curves/SvgRenderer.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Curves/Circle.h"
#include "Curves/Curve.h"
#include "Curves/Ellipse.h"
#include "Curves/Helix.h"

namespace {

constexpr double kPi = 3.1415926535897932384626433832795;
constexpr double kCos30 = 0.866025403784438646763723170753;
constexpr double kSin30 = 0.5;
constexpr int kWidth = 960;
constexpr int kHeight = 720;
constexpr int kMargin = 70;
constexpr int kSamples = 240;

struct Point2 {
    double x = 0.0;
    double y = 0.0;
};

struct Polyline {
    std::vector<Point2> points;
    Point2 marker;
    std::string color;
};


Point2 Project(const curves::Vec3& p) {
    return Point2{(p.x - p.y) * kCos30, (p.x + p.y) * kSin30 - p.z};
}


double MaxParameter(const curves::Curve& curve) {
    if (dynamic_cast<const curves::Helix*>(&curve) != nullptr) {
        return 6.0 * kPi;
    }
    return 2.0 * kPi;
}

const char* ColorFor(const curves::Curve& curve) {
    if (dynamic_cast<const curves::Circle*>(&curve) != nullptr) {
        return "#d62728";
    }
    if (dynamic_cast<const curves::Ellipse*>(&curve) != nullptr) {
        return "#1f77b4";
    }
    return "#2ca02c";
}

void ExtendBounds(const Point2& p, double& minX, double& maxX,
                  double& minY, double& maxY) {
    minX = std::min(minX, p.x);
    maxX = std::max(maxX, p.x);
    minY = std::min(minY, p.y);
    maxY = std::max(maxY, p.y);
}

} 

namespace curves {

void WriteCurvesSvg(const std::vector<std::shared_ptr<Curve>>& allCurves,
                    const std::string& filePath) {
    std::ofstream out(filePath);
    if (!out) {
        throw std::runtime_error("Cannot open SVG file for writing: " + filePath);
    }

    std::vector<Polyline> paths;
    paths.reserve(allCurves.size());

    double minX = 0.0;
    double maxX = 0.0;
    double minY = 0.0;
    double maxY = 0.0;

    const Point2 origin = Project(Vec3(0.0, 0.0, 0.0));
    const Point2 axisX = Project(Vec3(1.0, 0.0, 0.0));
    const Point2 axisY = Project(Vec3(0.0, 1.0, 0.0));
    const Point2 axisZ = Project(Vec3(0.0, 0.0, 1.0));

    for (const std::shared_ptr<Curve>& curvePtr : allCurves) {
        if (!curvePtr) {
            continue;
        }

        const Curve& curve = *curvePtr;
        Polyline path;
        path.color = ColorFor(curve);

        const double lastT = MaxParameter(curve);
        for (int i = 0; i <= kSamples; ++i) {
            const double t = lastT * static_cast<double>(i) / kSamples;
            const Point2 p = Project(curve.Evaluate(t).point);
            path.points.push_back(p);
            ExtendBounds(p, minX, maxX, minY, maxY);
        }

        path.marker = Project(curve.Evaluate(kPi / 4.0).point);
        ExtendBounds(path.marker, minX, maxX, minY, maxY);
        paths.push_back(path);
    }

    ExtendBounds(origin, minX, maxX, minY, maxY);
    ExtendBounds(axisX, minX, maxX, minY, maxY);
    ExtendBounds(axisY, minX, maxX, minY, maxY);
    ExtendBounds(axisZ, minX, maxX, minY, maxY);

    double spanX = maxX - minX;
    double spanY = maxY - minY;
    if (spanX < 1.0e-9) {
        spanX = 1.0;
    }
    if (spanY < 1.0e-9) {
        spanY = 1.0;
    }

    const double scale = std::min((kWidth - 2.0 * kMargin) / spanX,
                                  (kHeight - 2.0 * kMargin) / spanY);
    const double marginX = (kWidth - spanX * scale) / 2.0;
    const double marginY = (kHeight - spanY * scale) / 2.0;

    const auto toScreen = [&](const Point2& p) {
        return Point2{marginX + (p.x - minX) * scale,
                      kHeight - marginY - (p.y - minY) * scale};
    };

    const Point2 o = toScreen(origin);
    const Point2 ex = toScreen(axisX);
    const Point2 ey = toScreen(axisY);
    const Point2 ez = toScreen(axisZ);

    out << std::fixed << std::setprecision(2);
    out << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
        << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << kWidth
        << "\" height=\"" << kHeight << "\" viewBox=\"0 0 " << kWidth << ' '
        << kHeight << "\">\n"
        << "<rect width=\"100%\" height=\"100%\" fill=\"#fdfdfd\"/>\n"
        << "<g font-family=\"sans-serif\" font-size=\"18\" fill=\"#222222\">"
        << "<text x=\"25\" y=\"32\">3D curves hierarchy (isometric projection)</text>"
        << "</g>\n";


    out << "<g stroke=\"#999999\" stroke-width=\"1.5\" stroke-dasharray=\"6 4\">"
        << "<line x1=\"" << o.x << "\" y1=\"" << o.y << "\" x2=\"" << ex.x
        << "\" y2=\"" << ex.y << "\"/>"
        << "<line x1=\"" << o.x << "\" y1=\"" << o.y << "\" x2=\"" << ey.x
        << "\" y2=\"" << ey.y << "\"/>"
        << "<line x1=\"" << o.x << "\" y1=\"" << o.y << "\" x2=\"" << ez.x
        << "\" y2=\"" << ez.y << "\"/></g>\n";
    out << "<g font-family=\"sans-serif\" font-size=\"14\" fill=\"#666666\">"
        << "<text x=\"" << (ex.x + 6) << "\" y=\"" << (ex.y + 4) << "\">X</text>"
        << "<text x=\"" << (ey.x + 6) << "\" y=\"" << (ey.y + 4) << "\">Y</text>"
        << "<text x=\"" << (ez.x + 6) << "\" y=\"" << (ez.y + 4) << "\">Z</text>"
        << "</g>\n";


    for (const Polyline& path : paths) {
        out << "<polyline fill=\"none\" stroke=\"" << path.color
            << "\" stroke-width=\"2.5\" points=\"";
        for (const Point2& p : path.points) {
            const Point2 s = toScreen(p);
            out << s.x << ',' << s.y << ' ';
        }
        out << "\"/>\n";

        const Point2 m = toScreen(path.marker);
        out << "<circle cx=\"" << m.x << "\" cy=\"" << m.y
            << "\" r=\"4\" fill=\"#111111\"/>\n";
    }


    out << "<g font-family=\"sans-serif\" font-size=\"14\" fill=\"#333333\">"
        << "<circle cx=\"760\" cy=\"24\" r=\"5\" fill=\"#d62728\"/>"
        << "<text x=\"772\" y=\"29\">Circle</text>"
        << "<circle cx=\"760\" cy=\"46\" r=\"5\" fill=\"#1f77b4\"/>"
        << "<text x=\"772\" y=\"51\">Ellipse</text>"
        << "<circle cx=\"760\" cy=\"68\" r=\"5\" fill=\"#2ca02c\"/>"
        << "<text x=\"772\" y=\"73\">Helix</text>"
        << "<text x=\"25\" y=\"" << (kHeight - 20)
        << "\">Black dots mark t = PI/4. Count: " << paths.size() << "</text>"
        << "</g>\n";

    out << "</svg>\n";
}

} 
