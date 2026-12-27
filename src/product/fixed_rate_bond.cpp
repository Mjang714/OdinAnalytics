#include <oa/product/fixed_rate_bond.h>
#include <oa/product/product_base.h>
#include <oa/product/product_enum.h>

namespace oa::product
{
    //workout date is common bond date that for fixed rate bonds is just the end date.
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
}
