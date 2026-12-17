#include "bund/bond.hpp"
#include <stdexcept>
#include <chrono>
#include <vector>
#include <algorithm>

namespace bund {

    using namespace std::chrono;

    Bond::Bond(const double coupon_rate, const year_month_day maturity_date)
        : coupon_rate_(coupon_rate), maturity_date_(maturity_date) {
        
        if (coupon_rate < 0) {
            throw std::invalid_argument("coupon_rate negative");
        }

        if (!maturity_date.ok()) {
            throw std::invalid_argument("maturity_date must be a valid calendar date");
        }

    }
    
    std::vector<CashFlow> Bond::cash_flows(year_month_day settle) const {
        if (settle > maturity_date_) {
            throw std::invalid_argument("settle date cannot be later than maturity date");
        }

        std::vector<CashFlow> flows;
        
        year_month_day current_date = maturity_date_;
        while (current_date > settle) {
            flows.push_back({current_date, 100 * coupon_rate_});
            current_date -= years{1};
        }

        if (!flows.empty()) {
            flows.front().amount += 100.0;
        }

        std::ranges::reverse(flows);

        return flows;

    }


}