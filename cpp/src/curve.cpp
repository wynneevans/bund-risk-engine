#include "bund/curve.hpp"

#include <stdexcept>
#include <cmath>

namespace {

double decay_average(double x) {
    if (x == 0) {
        return 1;
    }
    return (1 - std::exp(-x)) / x;
}

}

namespace bund {

    Curve::Curve(const SvenssonParams& params) : params_(params) {
        double tau1 = params_.tau1;
        double tau2 = params_.tau2;

        if (tau1 <= 0)  {
            throw std::invalid_argument("tau1 zero or negative");
        }

        if (tau2 <= 0)  {
            throw std::invalid_argument("tau2 zero or negative");
        }
    };

    double Curve::zero_rate(double t) const {
        return params_.b0 
        + params_.b1 * decay_average(t / params_.tau1)
        + params_.b2 * (decay_average(t / params_.tau1) - std::exp(-t / params_.tau1))
        + params_.b3 * (decay_average(t / params_.tau2) - std::exp(-t / params_.tau2));
    }

    double Curve::discount_factor(double t) const {
        return std::pow(1 + zero_rate(t), -t);
    }
}