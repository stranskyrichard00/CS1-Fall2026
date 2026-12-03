#include "factorial.hpp"

int lastFactorialDigit(int number) {
    if (number <= 1) {
        return 1;
    }

    if (number >= 5) {
        return 0;
    }

    return (number * lastFactorialDigit(number - 1)) % 10;
}