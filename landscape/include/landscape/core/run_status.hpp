#pragma once

#include <concepts>
#include <cstddef>
#include <limits>

namespace lsc {

/// @brief Progress of a single run, seen by budgets and observers.
template <std::floating_point Fitness = double>
struct run_status {
    std::size_t evaluations = 0;
    Fitness best_fitness = std::numeric_limits<Fitness>::infinity();
};

}  // namespace lsc
