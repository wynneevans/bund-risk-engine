#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include "bund/bond.hpp"

#include <chrono>
#include <stdexcept>

using namespace std::chrono;
using Catch::Matchers::WithinAbs;


TEST_CASE("worked example") {
    const bund::Bond bond(0.025, 2030y / February / 15);
    const auto flows = bond.cash_flows(2026y / December / 17);
    REQUIRE(flows.size() == 4);
    
    for (std::size_t i = 0; i < 3; i++) {
        CHECK_THAT(flows[i].amount, WithinAbs(2.5, 1e-12));

        const auto expected_date = 2027y / February / 15 + years{static_cast<int>(i)};
        CHECK(flows[i].date == expected_date);
    }

    CHECK_THAT(flows[3].amount, WithinAbs(102.5, 1e-12));
    CHECK(flows[3].date == 2030y / February / 15);
}

TEST_CASE("settle on a coupon date") {
    const bund::Bond bond(0.025, 2030y / February / 15);
    const auto flows = bond.cash_flows(2027y / February / 15);
    REQUIRE(flows.size() == 3);
    CHECK(flows[0].date == 2028y / February / 15); 
}

TEST_CASE("settle on a day before maturity date") {
    const bund::Bond bond(0.025, 2030y / February / 15);
    const auto flows = bond.cash_flows(2030y / February / 14);
    REQUIRE(flows.size() == 1); 
    REQUIRE_THAT(flows[0].amount, WithinAbs(102.5, 1e-12));
}

TEST_CASE("settle on maturity date") {
    const bund::Bond bond(0.025, 2030y / February / 15);
    const auto flows = bond.cash_flows(2030y / February / 15);
    REQUIRE(flows.empty()); 
}

TEST_CASE("settle after maturity date") {
    const bund::Bond bond(0.025, 2030y / February / 15);
    REQUIRE_THROWS_AS(bond.cash_flows(2031y / December / 17), std::invalid_argument); 
}

TEST_CASE("invalid bond input throws") {
    REQUIRE_THROWS_AS(bund::Bond(0.025, 2030y / February / 30), std::invalid_argument);
    REQUIRE_THROWS_AS(bund::Bond(-0.025, 2030y / February / 15), std::invalid_argument);
}