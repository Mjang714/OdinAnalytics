#ifndef OA_DERIVED_TIME_CASHFLOW_STRUCT_H_
#define OA_DERIVED_TIME_CASHFLOW_STRUCT_H_

#include <ostream>

#include "derived_time/derived_time_enums.h"
#include "helpers/utils.h"
#include "oa/dllexport.h"
#include "oa/time/date.h"

namespace oa::derived_time {

// TODO: document
struct OA_DERIVED_TIME_API CashflowStruct {
	time::Date unadj_start_date;
	time::Date unadj_end_date;
	time::Date start_date;
	time::Date end_date;
	time::Date fixing_date;
	time::Date payment_date;
	double notional{};
	double rate{};
	double cashflow_amount{};
	double npv_cashflow_amount{};
	int days{};
	double day_count_fraction{};
	Currency cf_curr{};
	CashflowType cf_type{};

	bool operator==(const CashflowStruct& right_value) const = default;
};

// TODO: GoogleTest-specific function. consider replacing with operator<<
// TODO: Date implements operator<< which we can use instead of ToString()
inline void PrintTo(const CashflowStruct& cf, std::ostream* os)
{
	*os << "CashflowStruct {\n"
		<< "    unadj_start_date = " << cf.unadj_start_date.ToString() << "\n"
		<< "    unadj_end_date = " << cf.unadj_end_date.ToString() << "\n"
		<< "    start_date = " << cf.start_date.ToString() << "\n"
		<< "    end_date = " << cf.end_date.ToString() << "\n"
		<< "    fixing_date = " << cf.fixing_date.ToString() << "\n"
		<< "    payment_date = " << cf.payment_date.ToString() << "\n"
		<< "    notional = " << cf.notional << "\n"
		<< "    rate = " << cf.rate << "\n"
		<< "    cashflow_amount = " << cf.cashflow_amount << "\n"
		<< "    npv_cashflow_amount = " << cf.npv_cashflow_amount << "\n"
		<< "    days = " << cf.days << "\n"
		<< "    day_count_fraction = " << cf.day_count_fraction << "\n"
		<< "    cf_curr = " << oa::utils::EnumToInt<Currency>(cf.cf_curr) << "\n"
		<< "    cf_type = " << oa::utils::GetCleanName<CashflowType>(cf.cf_type) << "\n"
		<< "}";
}

}  // namespace oa::derived_time

#endif  // OA_DERIVED_TIME_CASHFLOW_STRUCT_H_
