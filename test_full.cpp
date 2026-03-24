#include "src/include/int2048.h"
#include <iostream>
#include <cassert>

using namespace sjtu;

void test_multiplication() {
    std::cout << "Testing multiplication..." << std::endl;

    // Test basic multiplication
    int2048 a("123");
    int2048 b("456");
    int2048 c = a * b;
    std::cout << "123 * 456 = " << c << std::endl;

    // Test with negative numbers
    int2048 d("-123");
    int2048 e("456");
    int2048 f = d * e;
    std::cout << "-123 * 456 = " << f << std::endl;

    int2048 g("123");
    int2048 h("-456");
    int2048 i = g * h;
    std::cout << "123 * -456 = " << i << std::endl;

    int2048 j("-123");
    int2048 k("-456");
    int2048 l = j * k;
    std::cout << "-123 * -456 = " << l << std::endl;

    // Test with zero
    int2048 m("123");
    int2048 n("0");
    int2048 o = m * n;
    std::cout << "123 * 0 = " << o << std::endl;

    // Test large numbers
    int2048 p("123456789");
    int2048 q("987654321");
    int2048 r = p * q;
    std::cout << "123456789 * 987654321 = " << r << std::endl;

    std::cout << "Multiplication tests completed!" << std::endl << std::endl;
}

void test_division() {
    std::cout << "Testing division (floor division)..." << std::endl;

    // Test basic division
    int2048 a("10");
    int2048 b("3");
    int2048 c = a / b;
    std::cout << "10 / 3 = " << c << " (expected: 3)" << std::endl;

    // Test negative numerator
    int2048 d("-10");
    int2048 e("3");
    int2048 f = d / e;
    std::cout << "-10 / 3 = " << f << " (expected: -4)" << std::endl;

    // Test negative denominator
    int2048 g("10");
    int2048 h("-3");
    int2048 i = g / h;
    std::cout << "10 / -3 = " << i << " (expected: -4)" << std::endl;

    // Test both negative
    int2048 j("-10");
    int2048 k("-3");
    int2048 l = j / k;
    std::cout << "-10 / -3 = " << l << " (expected: 3)" << std::endl;

    // Test exact division
    int2048 m("100");
    int2048 n("25");
    int2048 o = m / n;
    std::cout << "100 / 25 = " << o << " (expected: 4)" << std::endl;

    // Test division by larger number
    int2048 p("3");
    int2048 q("10");
    int2048 r = p / q;
    std::cout << "3 / 10 = " << r << " (expected: 0)" << std::endl;

    int2048 s("3");
    int2048 t("-10");
    int2048 u = s / t;
    std::cout << "3 / -10 = " << u << " (expected: -1)" << std::endl;

    std::cout << "Division tests completed!" << std::endl << std::endl;
}

void test_modulo() {
    std::cout << "Testing modulo..." << std::endl;

    // Test basic modulo
    int2048 a("10");
    int2048 b("3");
    int2048 c = a % b;
    std::cout << "10 % 3 = " << c << " (expected: 1)" << std::endl;

    // Test negative numerator
    int2048 d("-10");
    int2048 e("3");
    int2048 f = d % e;
    std::cout << "-10 % 3 = " << f << " (expected: 2)" << std::endl;

    // Test negative denominator
    int2048 g("10");
    int2048 h("-3");
    int2048 i = g % h;
    std::cout << "10 % -3 = " << i << " (expected: -2)" << std::endl;

    // Test both negative
    int2048 j("-10");
    int2048 k("-3");
    int2048 l = j % k;
    std::cout << "-10 % -3 = " << l << " (expected: -1)" << std::endl;

    // Test modulo with exact division
    int2048 m("100");
    int2048 n("25");
    int2048 o = m % n;
    std::cout << "100 % 25 = " << o << " (expected: 0)" << std::endl;

    std::cout << "Modulo tests completed!" << std::endl << std::endl;
}

void test_compound_operators() {
    std::cout << "Testing compound operators..." << std::endl;

    int2048 a("100");
    int2048 b("50");

    a += b;
    std::cout << "100 += 50 = " << a << " (expected: 150)" << std::endl;

    a -= int2048("30");
    std::cout << "150 -= 30 = " << a << " (expected: 120)" << std::endl;

    a *= int2048("2");
    std::cout << "120 *= 2 = " << a << " (expected: 240)" << std::endl;

    a /= int2048("3");
    std::cout << "240 /= 3 = " << a << " (expected: 80)" << std::endl;

    a %= int2048("7");
    std::cout << "80 %= 7 = " << a << " (expected: 3)" << std::endl;

    std::cout << "Compound operator tests completed!" << std::endl << std::endl;
}

int main() {
    std::cout << "=== Testing Full int2048 Implementation ===" << std::endl << std::endl;

    test_multiplication();
    test_division();
    test_modulo();
    test_compound_operators();

    std::cout << "=== All tests completed! ===" << std::endl;

    return 0;
}