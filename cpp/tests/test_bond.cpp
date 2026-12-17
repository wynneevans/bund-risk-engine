#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <catch2/generators/catch_generators.hpp>
#include "bund/bond.hpp"

#include <chrono>

using namespace std::chrono;
using Catch::Matchers::WithinAbs;

//Settle on a coupon date (15 Feb 2027)	That coupon is excluded; 3 flows ✓
//Settle the day before maturity	Just 102.5 ✓
//Settle at maturity	Empty list ✓
//Settle after maturity	Throws, as you chose ✓
//Maturity of 30 Feb 2030	Throws ✓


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