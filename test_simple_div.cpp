#include "src/include/int2048.h"
#include <iostream>

using namespace sjtu;

int main() {
    // Simple division test
    int2048 a("10");
    int2048 b("3");

    std::cout << "a = " << a << std::endl;
    std::cout << "b = " << b << std::endl;

    int2048 c = a / b;
    std::cout << "a / b = " << c << std::endl;

    // Test absolute values
    std::cout << "\nTesting absolute values:" << std::endl;
    int2048 d("10");
    int2048 e("-3");
    int2048 f = d / e;
    std::cout << "10 / -3 = " << f << std::endl;

    return 0;
}