#include "jde/all.hpp" // IWYU pragma: keep

#include <gtest/gtest.h>

#include <algorithm>
#include <functional>
#include <ranges>
#include <iostream>
#include <ranges>
#include <vector>

struct OStreamable_implementation {
    friend std::ostream &operator<<(std::ostream &os, const OStreamable_implementation &) {
        return os;
    }
};

struct IStreamable_implementation {
    friend std::istream &operator>>(std::istream &is, IStreamable_implementation &) { return is; }
};

struct Hashable_implementation {};

namespace std {
template <>
struct hash<Hashable_implementation> {
    size_t operator()(const Hashable_implementation &) { return 0; }
};
}; // namespace std

static_assert(jde::output_streamable<OStreamable_implementation>);
static_assert(jde::input_streamable<IStreamable_implementation>);
static_assert(jde::hashable<Hashable_implementation>);
static_assert(jde::is_specialization_of_v<std::vector<int>, std::vector>);
static_assert(std::is_same_v<decltype(jde::first(std::tuple<int, float>{})), int>);
static_assert(std::is_same_v<decltype(jde::second(std::tuple<int, float>{})), float>);
static_assert(std::is_same_v<decltype(jde::find(std::vector<int>{}, 1)), std::optional<int>>);

TEST(jde, static_tests_pass) { SUCCEED(); }

TEST(jde, visit_accepts_multiple_lambdas)
{
    struct Foo{};
    struct Bar{};

    using var = std::variant<Foo, Bar>;

    var v{Foo{}};

    jde::visit(v,
        [](const Foo& f){},
        [](const Bar& b){}
    );
}

TEST(jde, all_equal_on_empty_range_is_true)
{
    ASSERT_TRUE(jde::all_equal(std::views::empty<uint32_t>));
}


TEST(jde, all_equal_on_range_of_one_element_is_true)
{
    ASSERT_TRUE(jde::all_equal(std::views::repeat(1, 1)));
}


TEST(jde, all_equal_on_range_with_differing_last_element_is_false)
{
    ASSERT_FALSE(jde::all_equal(std::vector{1, 1, 1, 1, 2}));
}


TEST(jde, all_equal_on_range_of_equal_elements_is_true)
{
    ASSERT_TRUE(jde::all_equal(std::views::repeat(1, 30)));
}

TEST(jde, product_of_zero_elements_is_one)
{
    ASSERT_EQ(1, jde::product(std::vector<int>{}));
}

TEST(jde, top_n_of_range_with_n_elements_includes_whole_range)
{
    constexpr auto N = 3;

    const auto r = std::views::iota(0, N) | std::ranges::to<std::vector<int>>();
    const auto top_n = jde::top_n<N>(r);

    ASSERT_TRUE(
        std::ranges::all_of(r, [&](const auto& e){
            return std::ranges::contains(top_n, e);
        })
    );
}


TEST(jde, top_n_of_range_with_fewer_than_n_elements_includes_whole_range)
{
    constexpr auto M = 3;
    constexpr auto N = M + 1;

    const auto r = std::views::iota(0, M) | std::ranges::to<std::vector<int>>();
    const auto top_n = jde::top_n<N>(r);

    ASSERT_TRUE(
        std::ranges::all_of(r, [&](const auto& e){
            return std::ranges::contains(top_n, e);
        })
    );
}

TEST(jde, cycle_repeats_elements_of_n_long_input_after_n_iterations)
{
    constexpr auto N = 10;
    constexpr auto CYCLES_TO_TEST_OVER = 2;

    const auto r = std::views::iota(0, N) | std::ranges::to<std::vector<int>>();

    auto c1 = r | jde::cycle;
    auto c2 = r | jde::cycle | std::views::drop(N);

    ASSERT_TRUE(
        std::ranges::all_of(
            std::views::zip(std::move(c1), std::move(c2)) | std::views::take(N * CYCLES_TO_TEST_OVER),
            [](const auto& e){
                return jde::first(e) == jde::second(e);
            }
        )
    );

}

TEST(jde, find_in_vector_gives_assign_through_reference)
{
    static constexpr auto EXPECTED_VALUE = 2;
    static constexpr auto NOT_EXPECTED_VALUE = EXPECTED_VALUE + 1;
    static constexpr auto NEW_EXPECTED_VALUE = EXPECTED_VALUE + 3;

    std::vector<int> elems(3, NOT_EXPECTED_VALUE);
    elems.back() = EXPECTED_VALUE;

    auto maybeElem = jde::find(elems, EXPECTED_VALUE);

    EXPECT_TRUE(maybeElem.has_value());
    *maybeElem = NEW_EXPECTED_VALUE;

    ASSERT_EQ(elems.back(), NEW_EXPECTED_VALUE);
}

TEST(jde, reference_wrapper_assigns_through)
{
    static constexpr auto OLD_VALUE = 1;
    static constexpr auto NEW_VALUE = OLD_VALUE + 1;

    int storage = OLD_VALUE;

    jde::reference_wrapper<int> rint{storage};

    rint = NEW_VALUE;

    ASSERT_EQ(storage, NEW_VALUE);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
