#include "factorial.hpp"

#include <iostream>

using namespace std;

int main() {
    int testCases;
    cin >> testCases;

    while (testCases--) {
        int number;
        cin >> number;

        cout << lastFactorialDigit(number) << '\n';
    }

    return 0;
}