#include <oa/product/fixed_rate_bond.h>
#include <oa/product/product_base.h>
#include <oa/product/product_enum.h>

#include <algorithm>
#include <stdexcept>

#include "time/day_count/day_counter_factory.h"

namespace oa::product
{
    //workout date is common bond date that for fixed rate bonds is just the end date. It is used for other things in callabble bond and etc.
    FixedRateBond::FixedRateBond(
        const time::Date& start_date,
        const time::Date& end_date,
        const time::Date& interest_accrual,
        const time::Date& issue_date,
        const time::Tenor& freq,
        double notional,
        double coupon_rate,
        const time::DayCountRule& day_count_rule,
        const derived_time::CashflowGen::Options& params) :
        ProductBase(ProductType::kFixedRateBond),
        m_start_date_(start_date),
        m_mat_date_(end_date),
        m_int_acc_date_(interest_accrual),
        m_issue_date_(issue_date),
        m_reset_freq_(freq),
        m_notional_(notional),
        m_rate_(coupon_rate),
        m_day_count_rule_(day_count_rule),
        m_fixed_rate_cf_params_(params),
        m_workout_date_(end_date)
    {
        m_cf_ = derived_time::CashflowGen::CreateFixedCashflows(
                    m_start_date_,
                    m_mat_date_,
                    m_reset_freq_,
                    m_notional_,
                    m_rate_,
                    m_day_count_rule_,
                    m_fixed_rate_cf_params_
                );
    }

    ProductType FixedRateBond::Type(void) const noexcept
    {
        return m_prod_type;
    }

    const std::vector<derived_time::CashflowStruct>& FixedRateBond::GetCfs() const
    {
        return m_cf_;
    }

    double FixedRateBond::AccruedInterest(const time::Date& settlement_date) const
    {
        const auto valid_cf = std::find_if(m_cf_.begin(), m_cf_.end(), [&settlement_date](const auto& cashflow) {
            return cashflow.end_date > settlement_date;
        });
        // if you can't find the cashflow that hasn't settled yest then then there is no interest that accrued.
        if(valid_cf == m_cf_.end())
        {
            return 0.0;
        }
        auto day_count = time::DayCounterFactory::GenerateDayCounter(m_day_count_rule_);
        auto acc_days = static_cast<double>(day_count->DayCount(valid_cf->start_date, settlement_date));
        auto total_days = static_cast<double>(day_count->DayCount(valid_cf->start_date,valid_cf->end_date));
        return (acc_days/ total_days)* valid_cf->cashflow_amount;
    }

    double FixedRateBond::CouponAmount(const time::Date& coupon_date) const
    {
        for(const auto cf : m_cf_)
        {
            if(cf.start_date<= coupon_date && cf.end_date >= coupon_date)
            {
                return cf.cashflow_amount;
            }
        }
        throw std::logic_error("Invalid coupon date was given");
    }

    time::Date FixedRateBond::NextCouponDate(const time::Date& date) const
    {
        throw std::logic_error("NextCouponDate is not implemented");
    }

    time::Date FixedRateBond::PreviousCouponDate(const time::Date& date) const
    {
        throw std::logic_error("PreviousCouponDate is not implemented");
    }

    std::vector<derived_time::CashflowStruct> FixedRateBond::RemainingCashflows(
        const time::Date& settlement_date) const
    {
        std::vector<derived_time::CashflowStruct> valid_cf{};
        for(const auto & cf : m_cf_)
        {
            if(cf.payment_date >  settlement_date)
            {
                valid_cf.emplace_back(cf);
            }
        }
        return valid_cf;
    }

    double FixedRateBond::OutstandingNotional(const time::Date& date) const
    {
        //fi the date is after the maturity date then the notional principle was already paid out.
        if(date > m_mat_date_)
        {
            return 0.0;
        }

        return m_notional_;
    }
}
