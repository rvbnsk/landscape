#include <concepts>
#include <cstddef>
#include <landscape/core/concepts.hpp>
#include <random>
#include <span>
#include <string>
#include <vector>

namespace {

struct interval {
    using point_type = double;

    double lower = -5.0;
    double upper = 5.0;

    double sample(lsc::random_engine& rng) const
    {
        return std::uniform_real_distribution{ lower, upper }(rng);
    }

    bool contains(double x) const { return lower <= x && x <= upper; }
};

struct square {
    using space_type = interval;

    interval domain{};

    const interval& space() const { return domain; }

    static double operator()(double x) { return x * x; }
};

/// @brief Works with any problem, as a reference solver should.
struct sampler {
    template <lsc::Problem P>
    std::vector<lsc::problem_point_t<P>> ask(
        const P& problem,
        lsc::random_engine& rng)
    {
        return { problem.space().sample(rng) };
    }

    template <class Point, class Fitness>
    void tell(std::span<const lsc::evaluated<Point, Fitness>>)
    {
    }
};

struct evaluation_cap {
    std::size_t limit = 0;

    bool exhausted(const lsc::run_status<>& status) const
    {
        return status.evaluations >= limit;
    }
};

struct counter {
    std::size_t batches = 0;

    template <class Point, class Fitness>
    void observe(
        const lsc::run_status<Fitness>&,
        std::span<const lsc::evaluated<Point, Fitness>>)
    {
        ++batches;
    }
};

static_assert(lsc::SearchSpace<interval>);
static_assert(lsc::Problem<square>);
static_assert(lsc::Solver<sampler, square>);
static_assert(lsc::Budget<evaluation_cap>);
static_assert(lsc::Observer<counter, square>);

static_assert(std::same_as<lsc::fitness_t<square>, double>);
static_assert(
    std::same_as<lsc::evaluated_t<square>, lsc::evaluated<double, double>>);

struct no_point_type {
    double sample(lsc::random_engine&) const { return 0.0; }
    bool contains(double) const { return true; }
};

struct sample_returns_wrong_type {
    using point_type = double;

    int sample(lsc::random_engine&) const { return 0; }
    bool contains(double) const { return true; }
};

static_assert(!lsc::SearchSpace<no_point_type>);
static_assert(!lsc::SearchSpace<sample_returns_wrong_type>);
static_assert(!lsc::SearchSpace<int>);

struct integer_fitness {
    using space_type = interval;

    interval domain{};

    const interval& space() const { return domain; }

    static int operator()(double) { return 0; }
};

struct no_space {
    using space_type = interval;

    static double operator()(double x) { return x; }
};

static_assert(!lsc::Problem<integer_fitness>);
static_assert(!lsc::Problem<no_space>);
static_assert(!lsc::Problem<interval>);

struct asks_only {
    std::vector<double> ask(const square&, lsc::random_engine&) { return {}; }
};

struct asks_wrong_points {
    std::vector<std::string> ask(const square&, lsc::random_engine&)
    {
        return {};
    }

    void tell(std::span<const lsc::evaluated<double>>) {}
};

static_assert(!lsc::Solver<asks_only, square>);
static_assert(!lsc::Solver<asks_wrong_points, square>);
static_assert(!lsc::Solver<sampler, interval>);

static_assert(!lsc::Budget<int>);
static_assert(!lsc::Budget<evaluation_cap, int>);

static_assert(!lsc::Observer<sampler, square>);
static_assert(!lsc::Observer<counter, interval>);

}  // namespace
