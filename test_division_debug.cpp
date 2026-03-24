#include "src/include/int2048.h"
#include <iostream>

using namespace sjtu;

int main() {
    // Test divide_abs directly
    std::cout << "Testing divide_abs..." << std::endl;

    // Test 10 / 3
    std::vector<int> a = {0, 1}; // 10 in reverse (0 is units, 1 is tens)
    std::vector<int> b = {3};    // 3

    std::vector<int> result = divide_abs(a, b);

    std::cout << "10 / 3 = ";
    for (int i = result.size() - 1; i >= 0; i--) {
        std::cout << result[i];
    }
    std::cout << std::endl;

    // Test 100 / 25
    std::vector<int> c = {0, 0, 1}; // 100
    std::vector<int> d = {5, 2};    // 25 (reversed: 5 units, 2 tens)

    result = divide_abs(c, d);

    std::cout << "100 / 25 = ";
    for (int i = result.size() - 1; i >= 0; i--) {
        std::cout << result[i];
    }
    std::cout << std::endl;

    return 0;
}