#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "../src/factorial.hpp"

TEST_CASE("Small factorials") {
    CHECK(lastFactorialDigit(1) == 1);
    CHECK(lastFactorialDigit(2) == 2);
    CHECK(lastFactorialDigit(3) == 6);
    CHECK(lastFactorialDigit(4) == 4);
}

TEST_CASE("Factorials containing factors two and five") {
    CHECK(lastFactorialDigit(5) == 0);
    CHECK(lastFactorialDigit(6) == 0);
    CHECK(lastFactorialDigit(10) == 0);
}

TEST_CASE("Zero factorial") {
    CHECK(lastFactorialDigit(0) == 1);
}