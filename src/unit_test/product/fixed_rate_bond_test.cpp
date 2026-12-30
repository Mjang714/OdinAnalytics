#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "oa/product/fixed_rate_bond.h"
#include "oa/testing/cashflow_matchers.h"
#include "oa/testing/gtest.h"

namespace dt = oa::derived_time;
using ::testing::ContainerEq;


namespace
{
	class FixedRateBondTest : public ::testing::Test
	{
	protected:
		oa::product::FixedRateBond CreateBond() const
		{
			return oa::product::FixedRateBond(
				oa::time::Date(2026, 8, 15),
				oa::time::Date(2036, 8, 15),
				oa::time::Date(2026, 8, 15),
				oa::time::Date(2026, 8, 17),
				oa::time::Tenor("6M"),
				1000000.0,
				0.04625,
				oa::time::DayCountRule::kACT_ACT,
				oa::derived_time::CashflowGen::Options{}
					.date_direction(oa::derived_time::DateDirection::kBackward)
					.calc_type(oa::derived_time::CalcType::kUSTStreetConv)
					.currency(oa::derived_time::Currency::kUSD));
		}

		std::vector<dt::CashflowStruct> fixed_cf_bond{
			{"2026-8-15", "2027-2-15", "2026-8-15", "2027-2-15", "2026-8-15", "2027-2-15", 1000000.0, 0.04625, 23125.00, 0, 184, 0.504109589, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2027-2-15", "2027-8-15", "2027-2-15", "2027-8-15", "2027-2-15", "2027-8-15", 1000000.0, 0.04625, 23125.00, 0, 181, 0.495890411, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2027-8-15", "2028-2-15", "2027-8-15", "2028-2-15", "2027-8-15", "2028-2-15", 1000000.0, 0.04625, 23125.00, 0, 184, 0.503772737, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2028-2-15", "2028-8-15", "2028-2-15", "2028-8-15", "2028-2-15", "2028-8-15", 1000000.0, 0.04625, 23125.00, 0, 182, 0.49726776, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2028-8-15", "2029-2-15", "2028-8-15", "2029-2-15", "2028-8-15", "2029-2-15", 1000000.0, 0.04625, 23125.00, 0, 184, 0.503069092, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2029-2-15", "2029-8-15", "2029-2-15", "2029-8-15", "2029-2-15", "2029-8-15", 1000000.0, 0.04625, 23125.00, 0, 181, 0.495890411, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2029-8-15", "2030-2-15", "2029-8-15", "2030-2-15", "2029-8-15", "2030-2-15", 1000000.0, 0.04625, 23125.00, 0, 184, 0.504109589, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2030-2-15", "2030-8-15", "2030-2-15", "2030-8-15", "2030-2-15", "2030-8-15", 1000000.0, 0.04625, 23125.00, 0, 181, 0.495890411, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2030-8-15", "2031-2-15", "2030-8-15", "2031-2-15", "2030-8-15", "2031-2-15", 1000000.0, 0.04625, 23125.00, 0, 184, 0.504109589, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2031-2-15", "2031-8-15", "2031-2-15", "2031-8-15", "2031-2-15", "2031-8-15", 1000000.0, 0.04625, 23125.00, 0, 181, 0.495890411, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2031-8-15", "2032-2-15", "2031-8-15", "2032-2-15", "2031-8-15", "2032-2-15", 1000000.0, 0.04625, 23125.00, 0, 184, 0.503772737, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2032-2-15", "2032-8-15", "2032-2-15", "2032-8-15", "2032-2-15", "2032-8-15", 1000000.0, 0.04625, 23125.00, 0, 182, 0.49726776, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2032-8-15", "2033-2-15", "2032-8-15", "2033-2-15", "2032-8-15", "2033-2-15", 1000000.0, 0.04625, 23125.00, 0, 184, 0.503069092, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2033-2-15", "2033-8-15", "2033-2-15", "2033-8-15", "2033-2-15", "2033-8-15", 1000000.0, 0.04625, 23125.00, 0, 181, 0.495890411, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2033-8-15", "2034-2-15", "2033-8-15", "2034-2-15", "2033-8-15", "2034-2-15", 1000000.0, 0.04625, 23125.00, 0, 184, 0.504109589, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2034-2-15", "2034-8-15", "2034-2-15", "2034-8-15", "2034-2-15", "2034-8-15", 1000000.0, 0.04625, 23125.00, 0, 181, 0.495890411, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2034-8-15", "2035-2-15", "2034-8-15", "2035-2-15", "2034-8-15", "2035-2-15", 1000000.0, 0.04625, 23125.00, 0, 184, 0.504109589, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2035-2-15", "2035-8-15", "2035-2-15", "2035-8-15", "2035-2-15", "2035-8-15", 1000000.0, 0.04625, 23125.00, 0, 181, 0.495890411, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2035-8-15", "2036-2-15", "2035-8-15", "2036-2-15", "2035-8-15", "2036-2-15", 1000000.0, 0.04625, 23125.00, 0, 184, 0.503772737, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2036-2-15", "2036-8-15", "2036-2-15", "2036-8-15", "2036-2-15", "2036-8-15", 1000000.0, 0.04625, 23125.00, 0, 182, 0.49726776, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2036-2-15", "2036-8-15", "2036-2-15", "2036-8-15", "2036-2-15", "2036-8-15", 1000000.0, 1.0, 1000000.00, 0, 182, 0.49726776, dt::Currency::kUSD, dt::CashflowType::kPrincipal}
		};

		std::vector<dt::CashflowStruct> fixed_cf_remaining{
			{"2030-2-15", "2030-8-15", "2030-2-15", "2030-8-15", "2030-2-15", "2030-8-15", 1000000.0, 0.04625, 23125.00, 0, 181, 0.495890411, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2030-8-15", "2031-2-15", "2030-8-15", "2031-2-15", "2030-8-15", "2031-2-15", 1000000.0, 0.04625, 23125.00, 0, 184, 0.504109589, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2031-2-15", "2031-8-15", "2031-2-15", "2031-8-15", "2031-2-15", "2031-8-15", 1000000.0, 0.04625, 23125.00, 0, 181, 0.495890411, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2031-8-15", "2032-2-15", "2031-8-15", "2032-2-15", "2031-8-15", "2032-2-15", 1000000.0, 0.04625, 23125.00, 0, 184, 0.503772737, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2032-2-15", "2032-8-15", "2032-2-15", "2032-8-15", "2032-2-15", "2032-8-15", 1000000.0, 0.04625, 23125.00, 0, 182, 0.49726776, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2032-8-15", "2033-2-15", "2032-8-15", "2033-2-15", "2032-8-15", "2033-2-15", 1000000.0, 0.04625, 23125.00, 0, 184, 0.503069092, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2033-2-15", "2033-8-15", "2033-2-15", "2033-8-15", "2033-2-15", "2033-8-15", 1000000.0, 0.04625, 23125.00, 0, 181, 0.495890411, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2033-8-15", "2034-2-15", "2033-8-15", "2034-2-15", "2033-8-15", "2034-2-15", 1000000.0, 0.04625, 23125.00, 0, 184, 0.504109589, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2034-2-15", "2034-8-15", "2034-2-15", "2034-8-15", "2034-2-15", "2034-8-15", 1000000.0, 0.04625, 23125.00, 0, 181, 0.495890411, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2034-8-15", "2035-2-15", "2034-8-15", "2035-2-15", "2034-8-15", "2035-2-15", 1000000.0, 0.04625, 23125.00, 0, 184, 0.504109589, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2035-2-15", "2035-8-15", "2035-2-15", "2035-8-15", "2035-2-15", "2035-8-15", 1000000.0, 0.04625, 23125.00, 0, 181, 0.495890411, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2035-8-15", "2036-2-15", "2035-8-15", "2036-2-15", "2035-8-15", "2036-2-15", 1000000.0, 0.04625, 23125.00, 0, 184, 0.503772737, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2036-2-15", "2036-8-15", "2036-2-15", "2036-8-15", "2036-2-15", "2036-8-15", 1000000.0, 0.04625, 23125.00, 0, 182, 0.49726776, dt::Currency::kUSD, dt::CashflowType::kFixed},
			{"2036-2-15", "2036-8-15", "2036-2-15", "2036-8-15", "2036-2-15", "2036-8-15", 1000000.0, 1.0, 1000000.00, 0, 182, 0.49726776, dt::Currency::kUSD, dt::CashflowType::kPrincipal}
		};

		virtual void SetUp() override
		{

		}
		virtual void TearDown() override
		{

		}
	};

	TEST_F(FixedRateBondTest, AccruedInterest)
	{
		const auto bond = CreateBond();

		EXPECT_NEAR(
			bond.AccruedInterest(oa::time::Date(2026, 11, 9)),
			10808.423913043478,
			1e-8);
	}

	TEST_F(FixedRateBondTest, FIBondCashflows)
	{
		const auto bond = CreateBond();
		const auto bond_cf = bond.GetCfs();
		//check to see if the number of cashflows are the same
		ASSERT_EQ(bond_cf.size(), fixed_cf_bond.size());
		//check the cashflows themselves match
		EXPECT_THAT(bond_cf, ::testing::Pointwise(oa::testing::CashflowStructEq(), fixed_cf_bond));
	}

	TEST_F(FixedRateBondTest, OutstandingNotional)
	{
		const auto bond = CreateBond();

		EXPECT_DOUBLE_EQ(bond.OutstandingNotional(oa::time::Date(2027, 8, 15)), 1000000.0);
		EXPECT_DOUBLE_EQ(bond.OutstandingNotional(oa::time::Date(2036, 8, 16)), 0.0);
	}

	TEST_F(FixedRateBondTest, RemainingCashflows)
	{
		const auto bond = CreateBond();
		const auto remaining = bond.RemainingCashflows(oa::time::Date(2030, 8, 14));

		ASSERT_EQ(remaining.size(), fixed_cf_remaining.size());
		EXPECT_THAT(remaining, ::testing::Pointwise(oa::testing::CashflowStructEq(), fixed_cf_remaining));
	}

	#if 0
	TEST_F(FixedRateBondTest, CouponAmount)
	{
		const auto bond = CreateBond();
		const auto expected_amount = bond.GetCfs().front().cashflow_amount;

		EXPECT_NEAR(
			bond.CouponAmount(oa::time::Date(2027, 2, 15)),
			expected_amount,
			1e-8);
	}

	TEST_F(FixedRateBondTest, NextCouponDate)
	{
		const auto bond = CreateBond();

		EXPECT_EQ(
			bond.NextCouponDate(oa::time::Date(2027, 4, 1)),
			oa::time::Date(2027, 8, 15));
	}

	TEST_F(FixedRateBondTest, PreviousCouponDate)
	{
		const auto bond = CreateBond();

		EXPECT_EQ(
			bond.PreviousCouponDate(oa::time::Date(2027, 4, 1)),
			oa::time::Date(2027, 2, 15));
	}

	#endif
} // namespace
