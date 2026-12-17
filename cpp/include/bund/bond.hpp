#pragma once
#include <chrono>
#include <vector>

namespace bund {


struct CashFlow {
    std::chrono::year_month_day date;
    double amount;
};

class Bond {
    public:
        explicit Bond(const double coupon_rate, const std::chrono::year_month_day maturity_date);
        
        std::vector<CashFlow> cash_flows(std::chrono::year_month_day settle) const;

        double coupon_rate() const { return coupon_rate_; }

        std::chrono::year_month_day maturity_date() const { return maturity_date_; }
    
    private:
        double coupon_rate_;
        std::chrono::year_month_day maturity_date_;
};

}