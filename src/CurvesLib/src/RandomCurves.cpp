#include "Curves/RandomCurves.h"

#include <algorithm>
#include <random>

#include "Curves/Circle.h"
#include "Curves/Curve.h"
#include "Curves/Ellipse.h"
#include "Curves/Helix.h"

namespace curves {

std::vector<std::shared_ptr<Curve>> CreateRandomCurves(std::size_t count) {
    std::random_device device;
    return CreateRandomCurves(count, device());
}

std::vector<std::shared_ptr<Curve>> CreateRandomCurves(std::size_t count,
                                                       unsigned int seed) {
    std::mt19937 generator(seed);
    std::uniform_real_distribution<double> radiusDistribution(0.5, 5.0);
    std::uniform_real_distribution<double> stepDistribution(0.5, 3.0);




    std::vector<int> types(count);
    for (std::size_t i = 0; i < count; ++i) {
        types[i] = static_cast<int>(i % 3);
    }
    std::shuffle(types.begin(), types.end(), generator);

    std::vector<std::shared_ptr<Curve>> result;
    result.reserve(count);

    for (std::size_t i = 0; i < count; ++i) {
        switch (types[i]) {
        case 0:
            result.push_back(std::make_shared<Circle>(radiusDistribution(generator)));
            break;
        case 1:
            result.push_back(std::make_shared<Ellipse>(radiusDistribution(generator),
                                                       radiusDistribution(generator)));
            break;
        default:
            result.push_back(std::make_shared<Helix>(radiusDistribution(generator),
                                                     stepDistribution(generator)));
            break;
        }
    }

    return result;
}

} 
