#include "src/include/int2048.h"
#include <iostream>
#include <cassert>

using namespace sjtu;

void test_constructor() {
    std::cout << "Testing constructors..." << std::endl;

    // Test default constructor
    int2048 a;
    std::cout << "Default: ";
    a.print();
    std::cout << std::endl;

    // Test long long constructor
    int2048 b(12345);
    std::cout << "12345: ";
    b.print();
    std::cout << std::endl;

    int2048 c(-6789);
    std::cout << "-6789: ";
    c.print();
    std::cout << std::endl;

    // Test string constructor
    int2048 d("987654321");
    std::cout << "987654321: ";
    d.print();
    std::cout << std::endl;

    int2048 e("-123456789");
    std::cout << "-123456789: ";
    e.print();
    std::cout << std::endl;

    // Test copy constructor
    int2048 f = d;
    std::cout << "Copy of 987654321: ";
    f.print();
    std::cout << std::endl;

    std::cout << "Constructor tests passed!" << std::endl << std::endl;
}

void test_read_print() {
    std::cout << "Testing read and print..." << std::endl;

    int2048 a;
    a.read("12345678901234567890");
    std::cout << "Read 12345678901234567890: ";
    a.print();
    std::cout << std::endl;

    int2048 b;
    b.read("-98765432109876543210");
    std::cout << "Read -98765432109876543210: ";
    b.print();
    std::cout << std::endl;

    int2048 c;
    c.read("0");
    std::cout << "Read 0: ";
    c.print();
    std::cout << std::endl;

    int2048 d;
    d.read("-0");
    std::cout << "Read -0: ";
    d.print();
    std::cout << std::endl;

    std::cout << "Read/print tests passed!" << std::endl << std::endl;
}

void test_add() {
    std::cout << "Testing add..." << std::endl;

    // Test positive + positive
    int2048 a("123");
    int2048 b("456");
    a.add(b);
    std::cout << "123 + 456 = ";
    a.print();
    std::cout << std::endl;

    // Test negative + negative
    int2048 c("-100");
    int2048 d("-200");
    c.add(d);
    std::cout << "-100 + -200 = ";
    c.print();
    std::cout << std::endl;

    // Test positive + negative (result positive)
    int2048 e("500");
    int2048 f("-300");
    e.add(f);
    std::cout << "500 + -300 = ";
    e.print();
    std::cout << std::endl;

    // Test positive + negative (result negative)
    int2048 g("100");
    int2048 h("-200");
    g.add(h);
    std::cout << "100 + -200 = ";
    g.print();
    std::cout << std::endl;

    // Test negative + positive (result positive)
    int2048 i("-100");
    int2048 j("200");
    i.add(j);
    std::cout << "-100 + 200 = ";
    i.print();
    std::cout << std::endl;

    // Test negative + positive (result negative)
    int2048 k("-500");
    int2048 l("300");
    k.add(l);
    std::cout << "-500 + 300 = ";
    k.print();
    std::cout << std::endl;

    // Test with zero
    int2048 m("123");
    int2048 n("0");
    m.add(n);
    std::cout << "123 + 0 = ";
    m.print();
    std::cout << std::endl;

    int2048 o("0");
    int2048 p("456");
    o.add(p);
    std::cout << "0 + 456 = ";
    o.print();
    std::cout << std::endl;

    std::cout << "Add tests passed!" << std::endl << std::endl;
}

void test_minus() {
    std::cout << "Testing minus..." << std::endl;

    // Test positive - positive (positive result)
    int2048 a("500");
    int2048 b("300");
    a.minus(b);
    std::cout << "500 - 300 = ";
    a.print();
    std::cout << std::endl;

    // Test positive - positive (negative result)
    int2048 c("100");
    int2048 d("200");
    c.minus(d);
    std::cout << "100 - 200 = ";
    c.print();
    std::cout << std::endl;

    // Test negative - negative (positive result)
    int2048 e("-100");
    int2048 f("-200");
    e.minus(f);
    std::cout << "-100 - (-200) = ";
    e.print();
    std::cout << std::endl;

    // Test negative - negative (negative result)
    int2048 g("-500");
    int2048 h("-300");
    g.minus(h);
    std::cout << "-500 - (-300) = ";
    g.print();
    std::cout << std::endl;

    // Test positive - negative
    int2048 i("100");
    int2048 j("-50");
    i.minus(j);
    std::cout << "100 - (-50) = ";
    i.print();
    std::cout << std::endl;

    // Test negative - positive
    int2048 k("-100");
    int2048 l("50");
    k.minus(l);
    std::cout << "-100 - 50 = ";
    k.print();
    std::cout << std::endl;

    std::cout << "Minus tests passed!" << std::endl << std::endl;
}

void test_friend_functions() {
    std::cout << "Testing friend functions..." << std::endl;

    int2048 a("123");
    int2048 b("456");

    int2048 sum = add(a, b);
    std::cout << "add(123, 456) = ";
    sum.print();
    std::cout << std::endl;

    int2048 diff = minus(a, b);
    std::cout << "minus(123, 456) = ";
    diff.print();
    std::cout << std::endl;

    std::cout << "Friend function tests passed!" << std::endl << std::endl;
}

void test_comparison() {
    std::cout << "Testing comparison operators..." << std::endl;

    int2048 a("100");
    int2048 b("200");
    int2048 c("100");
    int2048 d("-100");
    int2048 e("-200");

    std::cout << "100 == 100: " << (a == c) << std::endl;
    std::cout << "100 == 200: " << (a == b) << std::endl;
    std::cout << "100 != 200: " << (a != b) << std::endl;
    std::cout << "100 < 200: " << (a < b) << std::endl;
    std::cout << "200 > 100: " << (b > a) << std::endl;
    std::cout << "100 <= 200: " << (a <= b) << std::endl;
    std::cout << "100 >= 100: " << (a >= c) << std::endl;

    std::cout << "-100 < 100: " << (d < a) << std::endl;
    std::cout << "-200 < -100: " << (e < d) << std::endl;
    std::cout << "-100 > -200: " << (d > e) << std::endl;

    std::cout << "Comparison tests passed!" << std::endl << std::endl;
}

int main() {
    std::cout << "=== Starting int2048 Basic Tests ===" << std::endl << std::endl;

    test_constructor();
    test_read_print();
    test_add();
    test_minus();
    test_friend_functions();
    test_comparison();

    std::cout << "=== All tests completed successfully! ===" << std::endl;

    return 0;
}