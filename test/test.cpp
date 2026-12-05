#include "jde/all.hpp" // IWYU pragma: keep
#include "jde/itertools.hpp"

#include <gtest/gtest.h>

#include <iostream>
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


int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
