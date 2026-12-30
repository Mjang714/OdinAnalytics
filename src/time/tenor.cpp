#include "tenor.h"

#include <cctype>
#include <cstddef>
#include <ostream>
#include <string_view>

#include "oa/string.h"

namespace oa {
namespace time {

////////////////////////////////////////////////////////////////////////////////
// Tenor::GroupLess                                                           //
////////////////////////////////////////////////////////////////////////////////

bool
Tenor::GroupLess::operator()(const Tenor& a, const Tenor& b) const noexcept
{
	// convert enum to ranking
	// TODO: can have this as a free function later
	auto rank = [](Tenors u) noexcept
	{
		switch (u) {
		case Tenors::kDays:
			return 0u;
		case Tenors::kWeeks:
			return 1u;
		case Tenors::kMonths:
			return 2u;
		case Tenors::kYears:
			return 3u;
		// bogus ranking value to ensure bad values are ordered last
		default:
			return 100u;
		}
	};
	// get a and b rank
	auto a_rank = rank(a.unit());
	auto b_rank = rank(b.unit());
	// if rank is the same, compare counts, otherwise compare ranks
	return (a_rank == b_rank) ? (a.count() < b.count()) : (a_rank < b_rank);
}

////////////////////////////////////////////////////////////////////////////////
// Tenor                                                                      //
////////////////////////////////////////////////////////////////////////////////

Tenor::Tenor(std::string_view str)
{
	// cannot be empty
	if (str.empty())
		throw std::runtime_error{"input string cannot be empty"};
	// iterator
	auto it = str.begin();
	// set sign
	m_number_ = (*it == '-') ? (it++, -1) : 1;
	// collect digits + check for nonzero count
	auto end = it;
	while (end != str.end() && is_digit(*end))
		end++;
	if (it == end)
		throw std::runtime_error{"input string missing count"};
	// convert range, update count, reset it
	m_number_ *= to<int>(it, end, unsafe);
	it = end;
	// set unit if valid
	if (it == str.end())
		throw std::runtime_error{"input string missing unit"};
	if (*it == 'D' || *it == 'W' || *it == 'M' || *it == 'Y')
		m_time_unit_ = Tenors{*it};
	else if (*it == 'd' || *it == 'w' || *it == 'm' || *it == 'y')
		m_time_unit_ = Tenors{*it - 32};       // 'a' - 'A' is 32
	else {
		char msg[] = "invalid time unit '-'";
		msg[sizeof msg - 3] = *it;             // extra -1 for '\0'
		throw std::runtime_error{msg};
	}
	// error if additional characters
	if (++it != str.end())
		throw std::runtime_error{"input string contains additional characters"};
}

Tenor::Tenor(int count, Tenors unit) noexcept
  : m_number_{count}, m_time_unit_{unit}
{}

Tenor Tenor::FlipSign() const
{
	// note: old implementation used the std::string ctor which is inefficient
	return {-count(), unit()};
}

std::pair<int, Tenors>Tenor::GetValues() const
{
	return {m_number_, m_time_unit_};
}

int
Tenor::count() const noexcept
{
	return m_number_;
}

Tenors
Tenor::unit() const noexcept
{
	return m_time_unit_;
}

Tenor
Tenor::operator-() const noexcept
{
	return {-m_number_, m_time_unit_};
}

bool
Tenor::operator==(const Tenor& other) const noexcept
{
	return (count() == other.count()) && (unit() == other.unit());
}

std::size_t
Tenor::hash() const noexcept
{
	// FNV prime
	constexpr auto prime = []() -> std::size_t
	{
		if constexpr (sizeof(std::size_t) == 4u)  // 32 bit
			return 0x1000193;
		else
			return 0x100000001b3;                 // 64 bit
	}();
	// initial result (offset)
	auto result = []() -> std::size_t
	{
		if constexpr (sizeof(std::size_t) == 4u)  // 32 bit
			return 0x811c9dc5;
		else
			return 0xcbf29ce484222325;            // 64 bit
	}();
	// hash tenor count byte-by-byte
	{
		auto num = count();
		// for each byte do multiply + XOR
		for (auto i = 0u; i < sizeof(decltype(num)); i++) {
			result *= prime;
			result ^= (0xFF & num);
			num >>= 8;
		}
	}
	// tenor unit fits in one byte so only hash low byte
	result *= prime;
	result ^= (0xFF & static_cast<int>(unit()));
	// done
	return result;
}

Tenor
Tenor::operator+(int shift) const noexcept
{
	return {count() + shift, unit()};
}

Tenor
Tenor::operator-(int shift) const noexcept
{
	return {count() - shift, unit()};
}

////////////////////////////////////////////////////////////////////////////////
// Tenor non-member operators                                                 //
////////////////////////////////////////////////////////////////////////////////

Tenor operator+(int shift, const Tenor& tenor) noexcept
{
	return tenor + shift;  // calls Tenor::operator+
}

std::ostream& operator<<(std::ostream& out, const Tenor& tenor)
{
	// convert enum value to lowercase (ASCII offset of 'a' - 'A' is 32)
	auto unit = static_cast<char>(static_cast<int>(tenor.unit()) + 32);
	// write
	return out << tenor.count() << unit;
}

}  // namespace time
}  // namespace oa
