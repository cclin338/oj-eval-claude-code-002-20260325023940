#include "src/include/int2048.h"
#include <iostream>
#include <fstream>
#include <string>

using namespace sjtu;

int main() {
    // Test with a small sample
    std::cout << "Testing with sample input format..." << std::endl;

    // Simulate reading from input
    std::string input = "5\n1 2\n-3 4\n5 -6\n-7 -8\n0 0\n";
    std::istringstream iss(input);

    int n;
    iss >> n;

    for (int i = 0; i < n; i++) {
        std::string s1, s2;
        iss >> s1 >> s2;

        int2048 a(s1);
        int2048 b(s2);

        std::cout << "Test " << i+1 << ": a=" << s1 << ", b=" << s2 << std::endl;

        // Test add
        int2048 sum = add(a, b);
        std::cout << "  a + b = ";
        sum.print();
        std::cout << std::endl;

        // Test minus
        int2048 diff = minus(a, b);
        std::cout << "  a - b = ";
        diff.print();
        std::cout << std::endl;
    }

    return 0;
}