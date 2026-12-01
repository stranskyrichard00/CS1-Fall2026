#include "hailstone.hpp"

using namespace std;

uint64_t hailstoneSum(uint64_t number) {
    // Base case: the sequence ends at 1.
    if (number == 1) {
        return 1;
    }

    if (number % 2 == 0) {
        return number + hailstoneSum(number / 2);
    }

    return number + hailstoneSum(3 * number + 1);
}