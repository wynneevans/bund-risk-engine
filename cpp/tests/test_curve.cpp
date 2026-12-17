#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <catch2/generators/catch_generators.hpp>
#include "bund/curve.hpp"

#include <stdexcept>

using Catch::Matchers::WithinAbs;

namespace {
const bund::SvenssonParams kParams = {
    .b0 = 0.04,
    .b1 = -0.01,
    .b2 = 1.0,
    .b3 = 1.0,
    .tau1 = 1.0,
    .tau2 = 1.0
};
}  // namespace

TEST_CASE("zero_rate(0) equals b0 + b1") {
    bund::SvenssonParams params = kParams;

    const bund::Curve curve(params);
    REQUIRE_THAT(curve.zero_rate(0), WithinAbs(params.b0 + params.b1, 1e-12));
}

TEST_CASE("discount_factor(0) equals 1") {
    bund::SvenssonParams params = kParams;
    const bund::Curve curve(params);
    REQUIRE_THAT(curve.discount_factor(0), WithinAbs(1.0, 1e-12));
}

TEST_CASE("non-positive tau1 throws") {
    bund::SvenssonParams params = kParams;
    params.tau1 = GENERATE(0.0, -1.0);
    REQUIRE_THROWS_AS(bund::Curve(params), std::invalid_argument);
}

TEST_CASE("non-positive tau2 throws") {
    bund::SvenssonParams params = kParams;
    params.tau2 = GENERATE(0.0, -1.0);
    REQUIRE_THROWS_AS(bund::Curve(params), std::invalid_argument);
}

TEST_CASE("flat curve equals b0") {
    bund::SvenssonParams params = kParams;
    params.b1 = 0;
    params.b2 = 0;
    params.b3 = 0;
    const bund::Curve curve(params);
    REQUIRE_THAT(curve.zero_rate(2), WithinAbs(params.b0, 1e-12));
}