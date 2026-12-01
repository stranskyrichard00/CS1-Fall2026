#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "../src/hailstone.hpp"

using namespace std;

TEST_CASE("Official samples") {
    CHECK(hailstoneSum(5) == 36);
    CHECK(hailstoneSum(7) == 288);
}

TEST_CASE("Base case") {
    CHECK(hailstoneSum(1) == 1);
}

TEST_CASE("Even starting numbers") {
    CHECK(hailstoneSum(2) == 3);
    CHECK(hailstoneSum(4) == 7);
    CHECK(hailstoneSum(8) == 15);
    CHECK(hailstoneSum(16) == 31);
}

TEST_CASE("Odd starting number") {
    // 3, 10, 5, 16, 8, 4, 2, 1
    CHECK(hailstoneSum(3) == 49);
}

TEST_CASE("Sum exceeds a 32-bit unsigned integer") {
    CHECK(hailstoneSum(4294967296ULL) == 8589934591ULL);
}