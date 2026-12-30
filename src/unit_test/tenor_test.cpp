#include "oa/time/tenor.h"

#include <cstddef>
#include <functional>
#include <set>
#include <tuple>
#include <unordered_set>
#include <utility>
#include <vector>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "oa/testing/gtest.h"
#include "oa/time/enums.h"

namespace {

/**
 * Template test fixture for the `Tenor` tests.
 *
 * @tparam T `oa::testing::index<I>` into the inputs tuple
 */
template <typename T>
class TenorTest : public ::testing::Test {};

// tag type for the Tenor::GroupLess test
struct TenorGroupLessTest {};

// tag type for the std::hash<Tenor> test
struct TenorHashSetTest {};

// tenor test unit test input cases
constexpr auto tenor_test_cases = std::make_tuple(
	// invalid ctor calls
	std::pair{"1OM", false},
	std::pair{"M10M", false},
	std::pair{"20983409M241092384901823M", false},
	std::pair{"1843209841903MM", false},
	std::pair{"M12341234M", false},
	std::pair{"12341234Y2310938490128y", false},
	// string ctor member check tests
	// note: includes the original ctor validity check test cases
	std::pair{"100M", std::pair{100, oa::time::Tenors::kMonths}},
	std::pair{"100d", std::pair{100, oa::time::Tenors::kDays}},
	std::pair{"1234123412Y", std::pair{1234123412, oa::time::Tenors::kYears}},
	std::pair{"5y", std::pair{5, oa::time::Tenors::kYears}},
	std::pair{"-10y", std::pair{-10, oa::time::Tenors::kYears}},
	std::pair{"100y", std::pair{100, oa::time::Tenors::kYears}},
	// unary negation tests
	std::tuple{"5y", std::negate{}, std::pair{-5, oa::time::Tenors::kYears}},
	std::tuple{"4m", std::negate{}, std::pair{-4, oa::time::Tenors::kMonths}},
	std::tuple{"-10d", std::negate{}, std::pair{10, oa::time::Tenors::kDays}},
	// Tenor +/- int tests
	std::tuple{
		std::pair{10, oa::time::Tenors::kWeeks},
		std::plus{},
		6,
		std::equal_to{},
		std::pair{16, oa::time::Tenors::kWeeks}
	},
	std::tuple{
		std::pair{15, oa::time::Tenors::kMonths},
		std::plus{},
		9,
		std::equal_to{},
		std::pair{24, oa::time::Tenors::kMonths}
	},
	std::tuple{
		std::pair{10, oa::time::Tenors::kDays},
		std::plus{},
		-3,
		std::equal_to{},
		std::pair{7, oa::time::Tenors::kDays}
	},
	std::tuple{
		std::pair{3, oa::time::Tenors::kMonths},
		std::minus{},
		2,
		std::equal_to{},
		std::pair{1, oa::time::Tenors::kMonths}
	},
	std::tuple{
		std::pair{1, oa::time::Tenors::kYears},
		std::minus{},
		-4,
		std::equal_to{},
		std::pair{5, oa::time::Tenors::kYears}
	},
	// int + Tenor tests
	std::tuple{
		5,
		std::plus{},
		std::pair{3, oa::time::Tenors::kYears},
		std::equal_to{},
		std::pair{8, oa::time::Tenors::kYears}
	},
	std::tuple{
		-3,
		std::plus{},
		std::pair{12, oa::time::Tenors::kMonths},
		std::equal_to{},
		std::pair{9, oa::time::Tenors::kMonths}
	},
	// Tenor::GroupLess and std::hash<Tenor> tests
	TenorGroupLessTest{},
	TenorHashSetTest{}
);

/**
 * Partial specialization for the `Tenor` tests.
 *
 * @tparam I Input index
 */
template <std::size_t I>
class TenorTest<oa::testing::index<I>> : public ::testing::Test {
protected:
	// ensure index is within bounds
	static_assert(I < std::tuple_size_v<decltype(tenor_test_cases)>);
	// count + unit pair representing Tenor inputs
	using tenor_inputs = std::pair<int, oa::time::Tenors>;

	/**
	 * Return the input element from `tenor_test_cases`.
	 */
	static constexpr auto input()
	{
		return std::get<I>(tenor_test_cases);
	}

	/**
	 * Test case dispatcher type.
	 *
	 * This determines what test is run based on the test case input type. We
	 * need to keep a free template parameter since explicit template
	 * specializations are prohibited in class scope.
	 *
	 * @tparam T type
	 */
	template <typename T, typename = void>
	struct dispatcher {};

	/**
	 * Dispatcher constraint type that checks if `T` is the same as `U`.
	 *
	 * @tparam T Input type
	 * @tparam U Target type
	 */
	template <typename T, typename U>
	using dispatch_t = std::enable_if_t<std::is_same_v<T, U>>;

	/**
	 * Partial specialization for ctor calls.
	 *
	 * @note We currently only test the case where we expected an exception.
	 *
	 * @tparam T type
	 */
	template <typename T>
	struct dispatcher<T, dispatch_t<T, std::pair<const char*, bool>> > {
		/**
		 * Check that the `Tenor` constructs or throws correctly.
		 */
		void operator()() const
		{
			// input string
			constexpr auto str = std::get<0>(input());
			// expected to succeed or throw
			if constexpr (std::get<1>(input()))
				EXPECT_NO_THROW(oa::time::Tenor{str});
			else
				EXPECT_ANY_THROW(oa::time::Tenor{str});
		}
	};

	/**
	 * Partial specialization for ordinary construction from string checks.
	 *
	 * @tparam T type
	 */
	template <typename T>
	struct dispatcher<T, dispatch_t<T, std::pair<const char*, tenor_inputs>> > {
		/**
		 * Check that the `Tenor` constructs appropriately from a string.
		 */
		void operator()() const
		{
			// input string
			constexpr auto str = std::get<0>(input());
			// expected count + unit
			// note: structured bindings cannot be constexpr until C++26
			auto [count, unit] = std::get<1>(input());
			// check
			oa::time::Tenor t1{str};
			oa::time::Tenor t2{count, unit};
			EXPECT_EQ(t2, t1);
		}
	};

	/**
	 * Partial specialization for negation tests.
	 *
	 * @tparam T type
	 */
	template <typename T>
	struct dispatcher<
		T,
		dispatch_t<
			T,
			std::tuple<const char*, std::negate<>, tenor_inputs>
		> > {
		/**
		 * Check that `Tenor` negation works as expected.
		 */
		void operator()() const
		{
			// input string, expected count, expected unit
			constexpr auto str = std::get<0>(input());
			auto [count, unit] = std::get<2>(input());
			// check
			oa::time::Tenor t1{str};
			oa::time::Tenor t2{count, unit};
			EXPECT_EQ(t2, -t1);
		}
	};

	/**
	 * Partial specialization for `Tenor` +/- tests.
	 *
	 * This is a partial specialization accepting `std::plus`, `std::minus`.
	 *
	 * @tparam O `std::plus<>` or `std::minus<>`
	 */
	template <typename O>
	struct dispatcher<
		std::tuple<
			tenor_inputs,     // Tenor (input)
			O,                // +/-
			int,              // int
			std::equal_to<>,  // ==
			tenor_inputs      // Tenor (expected)
		>,
		std::enable_if_t<
			std::is_same_v<O, std::plus<>> ||
			std::is_same_v<O, std::minus<>>
		> > {
		/**
		 * Check that `Tenor` addition with an `int` works as expected.
		 */
		void operator()() const
		{
			// input parameters, offset, expected parameters
			auto [c1, u1] = std::get<0>(input());
			auto i = std::get<2>(input());
			auto [c2, u2] = std::get<4>(input());
			// input + expected tenors
			oa::time::Tenor t1{c1, u1};
			oa::time::Tenor t2{c2, u2};
			// check
			if constexpr (std::is_same_v<O, std::plus<>>)
				EXPECT_EQ(t2, t1 + i);
			else
				EXPECT_EQ(t2, t1 - i);
		}
	};

	/**
	 * Partial specialization for `int` + `Tenor` tests.
	 *
	 * @tparam T type
	 */
	template <typename T>
	struct dispatcher<
		T,
		dispatch_t<
			T,
			std::tuple<
				int,              // int
				std::plus<>,      // +
				tenor_inputs,     // Tenor (input)
				std::equal_to<>,  // ==
				tenor_inputs      // Tenor (expected)
			>
		> > {
		/**
		 * Check that `int` addition with a `Tenor` works as expected.
		 */
		void operator()() const
		{
			// offset, input parameters, expected parameters
			auto i = std::get<0>(input());
			auto [c1, u1] = std::get<2>(input());
			auto [c2, u2] = std::get<4>(input());
			// check
			oa::time::Tenor t1{c1, u1};
			oa::time::Tenor t2{c2, u2};
			EXPECT_EQ(t2, i + t1);
		}
	};

	/**
	 * Partial specialization testing `Tenor::GroupLess` with `std::set`.
	 *
	 * @tparam T type
	 */
	template <typename T>
	struct dispatcher<T, dispatch_t<T, TenorGroupLessTest>> {
		/**
		 * Test that `Tenor::GroupLess` orders correctly with `std::set`.
		 */
		void operator()() const
		{
			using oa::time::Tenor;
			using oa::time::Tenors;
			// construct from initializer list
			std::set<Tenor, Tenor::GroupLess> tenors{
				{1, Tenors::kYears},
				{2, Tenors::kMonths},
				{3, Tenors::kWeeks},
				{4, Tenors::kDays},
				{1, Tenors::kDays},
				{2, Tenors::kWeeks},
				{3, Tenors::kMonths},
				{4, Tenors::kYears}
			};
			// vector of tenors in the expected order
			std::vector<Tenor> ref_tenors{
				{1, Tenors::kDays},
				{4, Tenors::kDays},
				{2, Tenors::kWeeks},
				{3, Tenors::kWeeks},
				{2, Tenors::kMonths},
				{3, Tenors::kMonths},
				{1, Tenors::kYears},
				{4, Tenors::kYears}
			};
			// compare
			// note: GoogleMock is smart enough to compare STL containers of
			// different type as long as the value_type types are the same
			EXPECT_THAT(tenors, ::testing::Pointwise(::testing::Eq(), ref_tenors));
		}
	};

	/**
	 * Partial specialization for `std::hash<Tenor>`.
	 *
	 * @tparam T type
	 */
	template <typename T>
	struct dispatcher<T, dispatch_t<T, TenorHashSetTest>> {
		/**
		 * Test that `std::hash<Tenor>` works with `std::unordered_set`.
		 */
		void operator()() const
		{
			using oa::time::Tenor;
			using oa::time::Tenors;
			// note: not in any particular order
			std::unordered_set<Tenor> tenors{
				{1, Tenors::kYears},
				{2, Tenors::kMonths},
				{3, Tenors::kWeeks},
				{4, Tenors::kDays},
				{1, Tenors::kDays},
				{2, Tenors::kWeeks},
				{3, Tenors::kMonths},
				{4, Tenors::kYears}
			};
			// should see all elements in the set
			EXPECT_EQ(8u, tenors.size());
			// all hash values should be unique
			// note: one might be tempted to check the buckets in the set to
			// see if each bucket has <=1 element, but elements with different
			// hashes can end up in the same bucket anyways. it's better to
			// ensure that all the hashes are unique values
			std::unordered_set<std::size_t> hashes;
			for (const auto& tenor : tenors)
				hashes.insert(std::hash<Tenor>{}(tenor));
			// should be exactly 8 different hash values
			EXPECT_EQ(8u, hashes.size());
		}
	};

	/**
	 * Dispatch and evaluate the resulting test.
	 */
	void operator()() const
	{
		dispatcher<std::remove_const_t<decltype(input())>>{}();
	}
};

// instantiate input types
TYPED_TEST_SUITE(
	TenorTest,
	oa::testing::index_types<std::tuple_size_v<decltype(tenor_test_cases)>>
);

/**
 * Run the specified test.
 */
TYPED_TEST(TenorTest, Test)
{
	(*this)();
}

}  // namespace
