#ifndef LSC_CORE_EVALUATED_HPP
#define LSC_CORE_EVALUATED_HPP

#include <concepts>

namespace lsc {

// Candidate point paired with its objective value (lower is better).
template <class Point, std::floating_point Fitness = double>
struct evaluated {
    Point point;
    Fitness fitness;
};

}  // namespace lsc

#endif  // LSC_CORE_EVALUATED_HPP
