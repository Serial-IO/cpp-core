module cpp_core;

import std;
import :status;

namespace cpp_core::status_codes::detail::tests
{

template <std::int64_t CatCode> struct FakeCategory : CategoryBase<FakeCategory<CatCode>>
{
    static constexpr ValueType kCategoryCode = CatCode;

    template <ValueType Local> static consteval auto call() -> ValueType
    {
        return CategoryBase<FakeCategory>::template computeValue<Local>();
    }
};

static_assert(FakeCategory<1>::call<0>() == -100);
static_assert(FakeCategory<1>::call<42>() == -142);
static_assert(FakeCategory<3>::call<7>() == -307);
static_assert(FakeCategory<0>::call<0>() == 0);
static_assert(FakeCategory<0>::call<1>() == -1);
static_assert(FakeCategory<2>::call<99>() == -299);
static_assert(FakeCategory<1>::call<1>() - FakeCategory<1>::call<0>() == -1);
static_assert(FakeCategory<1>::call<99>() > FakeCategory<2>::call<0>());

inline constexpr ValueType kMaxSafeCat =
    (std::numeric_limits<ValueType>::max() - kCategoryMultiplier + 1) / kCategoryMultiplier;
static_assert(kMaxSafeCat > 1'000'000);
static_assert(FakeCategory<kMaxSafeCat>::call<0>() == -(kMaxSafeCat * kCategoryMultiplier));
static_assert(FakeCategory<kMaxSafeCat>::call<99>() > std::numeric_limits<ValueType>::min());

} // namespace cpp_core::status_codes::detail::tests
