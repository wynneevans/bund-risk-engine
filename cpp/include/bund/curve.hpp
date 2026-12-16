#pragma once

namespace bund {

// b0-b3 are decimals (0.03 means 3%), tau1 and tau2 are in years.
// Bundesbank publishes b0-b3 in percent, so divide by 100 first.
struct SvenssonParams {
    double b0;
    double b1;
    double b2;
    double b3;
    double tau1;
    double tau2;

};

class Curve {
    public:
        explicit Curve(const SvenssonParams& params);

        // t is in years. Rates are annually compounded decimals, so
        // discount_factor(t) = (1 + zero_rate(t))^-t.
        double zero_rate(double t) const;
        double discount_factor(double t) const;

    private:
        SvenssonParams params_;

};

}