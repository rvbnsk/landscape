#pragma once

#include <concepts>

namespace lsc {

/// @brief Candidate point with its objective value (lower is better).
template <class Point, std::floating_point Fitness = double>
struct evaluated {
    Point point;
    Fitness fitness;
};

}  // namespace lsc
