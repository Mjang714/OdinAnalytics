#ifndef UNIT_TEST_CASHFLOW_MATCHERS_H_
#define UNIT_TEST_CASHFLOW_MATCHERS_H_

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <utility>
#include <cmath>

namespace oa::testing{
    MATCHER(CashflowStructEq, "CashflowStruct equality with floating-point tolerance")
    {
        const auto& actual = std::get<0>(arg);
        const auto& expected = std::get<1>(arg);

        return actual.unadj_start_date == expected.unadj_start_date &&
            actual.unadj_end_date == expected.unadj_end_date &&
            actual.start_date == expected.start_date &&
            actual.end_date == expected.end_date &&
            actual.fixing_date == expected.fixing_date &&
            actual.payment_date == expected.payment_date &&
            std::abs(actual.notional - expected.notional) <= 1e-8 &&
            std::abs(actual.rate - expected.rate) <= 1e-12 &&
            std::abs(actual.cashflow_amount - expected.cashflow_amount) <= 1e-8 &&
            std::abs(actual.npv_cashflow_amount - expected.npv_cashflow_amount) <= 1e-8 &&
            actual.days == expected.days &&
            std::abs(actual.day_count_fraction - expected.day_count_fraction) <= 1e-9 &&
            actual.cf_curr == expected.cf_curr &&
            actual.cf_type == expected.cf_type;
    }
};
#endif //UNIT_TEST_CASHFLOW_MATCHERS_H_
