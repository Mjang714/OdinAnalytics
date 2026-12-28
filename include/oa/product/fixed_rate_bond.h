#ifndef OA_PRODUCT_FIXED_RATE_BOND_H_
#define OA_PRODUCT_FIXED_RATE_BOND_H_

#include "oa/product/product_base.h"
#include "oa/dllexport.h"
#include "oa/product/product_enum.h"
#include "derived_time/cashflow_gen/cashflow_gen.h"
#include "derived_time/cashflow_gen/cashflow_struct.h"
#include "derived_time/date_formula/business_date_formula.h"
#include "derived_time/derived_time_enums.h"
#include "oa/time/date.h"
#include "oa/time/enums.h"

#include <vector>

namespace oa::product
{
    class OA_PRODUCT_API FixedRateBond : public ProductBase
    {
        public:
            virtual ProductType Type() const noexcept override;
            //feel like we should bbuild some kind of product struct to carry some optional dates. Also not dealing with the cusip, isin, bbg id
            FixedRateBond(
                const time::Date& start_date,
                const time::Date& end_date,
                const time::Date& interest_accrual,
                const time::Date& issue_date,
                const time::Tenor& freq,
                double notional,
                double coupon_rate,
                const time::DayCountRule& day_count_rule,
                const derived_time::CashflowGen::Options& params
                );
            const std::vector<derived_time::CashflowStruct>& GetCfs() const;
            //maybe we should make the settlement date otional and if it is not given default using bond convention based on currency/calendar/and etc and etc but I am not sure if that is one layer up
            double AccruedInterest(const time::Date& settlement_date) const;
            double CouponAmount(const time::Date& coupon_date) const;
            time::Date NextCouponDate(const time::Date& date) const;
            time::Date PreviousCouponDate(const time::Date& date) const;
            std::vector<derived_time::CashflowStruct> RemainingCashflows(const time::Date& settlement_date) const;
            double OutstandingNotional(const time::Date& date) const;

        private:
            time::Date m_start_date_, m_mat_date_, m_int_acc_date_, m_issue_date_,m_workout_date_;
		    double m_notional_, m_rate_;
		    time::Tenor m_reset_freq_;
            derived_time::CashflowGen::Options m_fixed_rate_cf_params_;
            std::string m_cusip_, m_isin_, m_figi, m_sedol_1;
            std::vector<derived_time::CashflowStruct> m_cf_;
		    time::DayCountRule m_day_count_rule_;

    };
}

#endif //OA_PRODUCT_FIXED_RATE_BOND_H_
