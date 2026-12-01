#include "hailstone.hpp"

#include <iostream>

using namespace std;


int main() {
    uint64_t number;
    cin >> number;

    cout << hailstoneSum(number) << '\n';

    return 0;
}