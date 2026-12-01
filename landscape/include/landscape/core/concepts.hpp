#ifndef LSC_CORE_CONCEPTS_HPP
#define LSC_CORE_CONCEPTS_HPP

#include <concepts>
#include <landscape/core/evaluated.hpp>
#include <landscape/core/run_status.hpp>
#include <random>
#include <ranges>
#include <span>
#include <type_traits>

namespace lsc {

// One fully specified engine keeps runs reproducible across platforms.
using random_engine = std::mt19937_64;

template <class S>
using point_t = typename S::point_type;

template <class S>
concept SearchSpace =
    requires { typename S::point_type; } && std::copyable<point_t<S>>
    && requires(const S& space, random_engine& rng, const point_t<S>& x) {
           { space.sample(rng) } -> std::same_as<point_t<S>>;
           { space.contains(x) } -> std::convertible_to<bool>;
       };

template <class P>
using space_t = typename P::space_type;

template <class P>
using problem_point_t = point_t<space_t<P>>;

// Objective function over a search space, minimised.
template <class P>
concept Problem =
    requires { typename P::space_type; } && SearchSpace<space_t<P>>
    && requires(const P& problem, const problem_point_t<P>& x) {
           { problem.space() } -> std::convertible_to<const space_t<P>&>;
           { problem(x) } -> std::floating_point;
       };

template <Problem P>
using fitness_t = std::remove_cvref_t<
    std::invoke_result_t<const P&, const problem_point_t<P>&>>;

template <Problem P>
using evaluated_t = evaluated<problem_point_t<P>, fitness_t<P>>;

template <class R, class Point>
concept CandidateRange =
    std::ranges::input_range<R>
    && std::convertible_to<std::ranges::range_reference_t<R>, Point>;

// Ask/tell algorithm: proposes candidates, the framework evaluates them and
// hands the results back.
template <class A, class P>
concept Solver = Problem<P>
                 && requires(
                     A& solver,
                     const P& problem,
                     random_engine& rng,
                     std::span<const evaluated_t<P>> results) {
                        {
                            solver.ask(problem, rng)
                        } -> CandidateRange<problem_point_t<P>>;
                        solver.tell(results);
                    };

// Stopping condition of a run.
template <class B, class Fitness = double>
concept Budget =
    std::floating_point<Fitness>
    && requires(const B& budget, const run_status<Fitness>& status) {
           { budget.exhausted(status) } -> std::convertible_to<bool>;
       };

// Receives every batch of evaluations after the solver has been told.
template <class O, class P>
concept Observer = Problem<P>
                   && requires(
                       O& observer,
                       const run_status<fitness_t<P>>& status,
                       std::span<const evaluated_t<P>> results) {
                          observer.observe(status, results);
                      };

}  // namespace lsc

#endif  // LSC_CORE_CONCEPTS_HPP
