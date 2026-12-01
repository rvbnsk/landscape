#ifndef LSC_CORE_RUN_STATUS_HPP
#define LSC_CORE_RUN_STATUS_HPP

#include <concepts>
#include <cstddef>
#include <limits>

namespace lsc {

// Progress of a single run, seen by budgets and observers.
template <std::floating_point Fitness = double>
struct run_status {
    std::size_t evaluations = 0;
    Fitness best_fitness = std::numeric_limits<Fitness>::infinity();
};

}  // namespace lsc

#endif  // LSC_CORE_RUN_STATUS_HPP
