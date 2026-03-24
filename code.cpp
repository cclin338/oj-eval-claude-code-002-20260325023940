#ifndef SJTU_BIGINTEGER
#define SJTU_BIGINTEGER

// Integer 1:
// Implement a signed big integer class that only needs to support simple addition and subtraction

// Integer 2:
// Implement a signed big integer class that supports addition, subtraction, multiplication, and division, and overload related operators

// Do not use any header files other than the following
#include <complex>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <vector>

// Do not use "using namespace std;"

namespace sjtu {
class int2048 {
private:
  std::vector<int> digits;  // digits stored in reverse order (LSB at index 0)
  bool is_negative;

  // Helper functions
  friend int compare_abs(const std::vector<int> &a, const std::vector<int> &b);
  friend std::vector<int> add_abs(const std::vector<int> &a, const std::vector<int> &b);
  friend std::vector<int> subtract_abs(const std::vector<int> &a, const std::vector<int> &b);
  friend std::vector<int> multiply_abs(const std::vector<int> &a, const std::vector<int> &b);
  friend std::vector<int> divide_abs(const std::vector<int> &a, const std::vector<int> &b);
  friend void remove_leading_zeros(std::vector<int> &digits);

public:
  // Constructors
  int2048();
  int2048(long long);
  int2048(const std::string &);
  int2048(const int2048 &);

  // The parameter types of the following functions are for reference only, you can choose to use constant references or not
  // If needed, you can add other required functions yourself
  // ===================================
  // Integer1
  // ===================================

  // Read a big integer
  void read(const std::string &);
  // Output the stored big integer, no need for newline
  void print();

  // Add a big integer
  int2048 &add(const int2048 &);
  // Return the sum of two big integers
  friend int2048 add(int2048, const int2048 &);

  // Subtract a big integer
  int2048 &minus(const int2048 &);
  // Return the difference of two big integers
  friend int2048 minus(int2048, const int2048 &);

  // ===================================
  // Integer2
  // ===================================

  int2048 operator+() const;
  int2048 operator-() const;

  int2048 &operator=(const int2048 &);

  int2048 &operator+=(const int2048 &);
  friend int2048 operator+(int2048, const int2048 &);

  int2048 &operator-=(const int2048 &);
  friend int2048 operator-(int2048, const int2048 &);

  int2048 &operator*=(const int2048 &);
  friend int2048 operator*(int2048, const int2048 &);

  int2048 &operator/=(const int2048 &);
  friend int2048 operator/(int2048, const int2048 &);

  int2048 &operator%=(const int2048 &);
  friend int2048 operator%(int2048, const int2048 &);

  friend std::istream &operator>>(std::istream &, int2048 &);
  friend std::ostream &operator<<(std::ostream &, const int2048 &);

  friend bool operator==(const int2048 &, const int2048 &);
  friend bool operator!=(const int2048 &, const int2048 &);
  friend bool operator<(const int2048 &, const int2048 &);
  friend bool operator>(const int2048 &, const int2048 &);
  friend bool operator<=(const int2048 &, const int2048 &);
  friend bool operator>=(const int2048 &, const int2048 &);
};
} // namespace sjtu

#endif

#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace sjtu {

// Helper function to remove leading zeros
void remove_leading_zeros(std::vector<int> &digits) {
    while (digits.size() > 1 && digits.back() == 0) {
        digits.pop_back();
    }
}

// Constructor implementations
int2048::int2048() : is_negative(false) {
    digits.push_back(0);
}

int2048::int2048(long long num) {
    if (num == 0) {
        digits.push_back(0);
        is_negative = false;
        return;
    }

    is_negative = num < 0;
    if (num < 0) num = -num;

    while (num > 0) {
        digits.push_back(num % 10);
        num /= 10;
    }
}

int2048::int2048(const std::string &str) {
    read(str);
}

int2048::int2048(const int2048 &other)
    : digits(other.digits), is_negative(other.is_negative) {}

// Read a big integer from string
void int2048::read(const std::string &s) {
    digits.clear();
    is_negative = false;

    if (s.empty()) {
        digits.push_back(0);
        return;
    }

    size_t start = 0;
    if (s[0] == '-') {
        is_negative = true;
        start = 1;
    } else if (s[0] == '+') {
        start = 1;
    }

    // Skip leading zeros
    while (start < s.size() && s[start] == '0') {
        start++;
    }

    // If all digits are zeros or string is empty after sign
    if (start == s.size()) {
        digits.push_back(0);
        is_negative = false;
        return;
    }

    // Read digits in reverse order
    for (int i = s.size() - 1; i >= static_cast<int>(start); i--) {
        if (!std::isdigit(s[i])) {
            throw std::invalid_argument("Invalid character in number string");
        }
        digits.push_back(s[i] - '0');
    }

    remove_leading_zeros(digits);
}

// Print the stored big integer
void int2048::print() {
    if (is_negative && !(digits.size() == 1 && digits[0] == 0)) {
        std::cout << '-';
    }

    for (int i = digits.size() - 1; i >= 0; i--) {
        std::cout << digits[i];
    }
}

// Compare absolute values
int compare_abs(const std::vector<int> &a, const std::vector<int> &b) {
    if (a.size() != b.size()) {
        return a.size() > b.size() ? 1 : -1;
    }

    for (int i = a.size() - 1; i >= 0; i--) {
        if (a[i] != b[i]) {
            return a[i] > b[i] ? 1 : -1;
        }
    }

    return 0;
}

// Add absolute values (a and b are non-negative, a >= b)
std::vector<int> add_abs(const std::vector<int> &a, const std::vector<int> &b) {
    std::vector<int> result;
    int carry = 0;

    for (size_t i = 0; i < a.size(); i++) {
        int sum = a[i] + carry;
        if (i < b.size()) sum += b[i];

        result.push_back(sum % 10);
        carry = sum / 10;
    }

    if (carry > 0) {
        result.push_back(carry);
    }

    return result;
}

// Subtract absolute values (a and b are non-negative, a >= b)
std::vector<int> subtract_abs(const std::vector<int> &a, const std::vector<int> &b) {
    std::vector<int> result;
    int borrow = 0;

    for (size_t i = 0; i < a.size(); i++) {
        int diff = a[i] - borrow;
        if (i < b.size()) diff -= b[i];

        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }

        result.push_back(diff);
    }

    remove_leading_zeros(result);
    return result;
}

// Add a big integer (in-place)
int2048 &int2048::add(const int2048 &other) {
    // Handle zero cases
    if (other.digits.size() == 1 && other.digits[0] == 0) {
        return *this;
    }

    if (digits.size() == 1 && digits[0] == 0) {
        *this = other;
        return *this;
    }

    // Same sign: add absolute values
    if (is_negative == other.is_negative) {
        // Make sure *this has more or equal digits
        if (digits.size() < other.digits.size()) {
            digits.resize(other.digits.size(), 0);
        }

        std::vector<int> other_digits = other.digits;
        if (other_digits.size() < digits.size()) {
            other_digits.resize(digits.size(), 0);
        }

        digits = add_abs(digits, other_digits);
        // Sign remains the same
    } else {
        // Different signs: subtract absolute values
        int cmp = compare_abs(digits, other.digits);

        if (cmp == 0) {
            // Absolute values are equal, result is zero
            digits = {0};
            is_negative = false;
        } else if (cmp > 0) {
            // |this| > |other|
            digits = subtract_abs(digits, other.digits);
            // Sign remains the same as *this
        } else {
            // |this| < |other|
            digits = subtract_abs(other.digits, digits);
            is_negative = other.is_negative;
        }
    }

    return *this;
}

// Return the sum of two big integers
int2048 add(int2048 a, const int2048 &b) {
    return a.add(b);
}

// Subtract a big integer (in-place)
int2048 &int2048::minus(const int2048 &other) {
    // Create a copy with flipped sign
    int2048 neg_other = other;
    neg_other.is_negative = !neg_other.is_negative;

    // Use add with the negated value
    return add(neg_other);
}

// Return the difference of two big integers
int2048 minus(int2048 a, const int2048 &b) {
    return a.minus(b);
}

// ===================================
// Integer2 implementations (stubs for now)
// ===================================

int2048 int2048::operator+() const {
    return *this;
}

int2048 int2048::operator-() const {
    int2048 result = *this;
    if (!(result.digits.size() == 1 && result.digits[0] == 0)) {
        result.is_negative = !result.is_negative;
    }
    return result;
}

int2048 &int2048::operator=(const int2048 &other) {
    if (this != &other) {
        digits = other.digits;
        is_negative = other.is_negative;
    }
    return *this;
}

int2048 &int2048::operator+=(const int2048 &other) {
    return add(other);
}

int2048 operator+(int2048 a, const int2048 &b) {
    return a.add(b);
}

int2048 &int2048::operator-=(const int2048 &other) {
    return minus(other);
}

int2048 operator-(int2048 a, const int2048 &b) {
    return a.minus(b);
}

// Multiply absolute values
std::vector<int> multiply_abs(const std::vector<int> &a, const std::vector<int> &b) {
    size_t len_a = a.size();
    size_t len_b = b.size();
    std::vector<int> result(len_a + len_b, 0);

    for (size_t i = 0; i < len_a; i++) {
        int carry = 0;
        for (size_t j = 0; j < len_b; j++) {
            int product = a[i] * b[j] + result[i + j] + carry;
            result[i + j] = product % 10;
            carry = product / 10;
        }
        if (carry > 0) {
            result[i + len_b] += carry;
        }
    }

    remove_leading_zeros(result);
    return result;
}

int2048 &int2048::operator*=(const int2048 &other) {
    // Handle zero cases
    if ((digits.size() == 1 && digits[0] == 0) ||
        (other.digits.size() == 1 && other.digits[0] == 0)) {
        digits = {0};
        is_negative = false;
        return *this;
    }

    // Multiply absolute values
    digits = multiply_abs(digits, other.digits);

    // Determine sign: negative if signs are different
    is_negative = (is_negative != other.is_negative);

    return *this;
}

int2048 operator*(int2048 a, const int2048 &b) {
    return a *= b;
}

// Divide absolute values (a >= b, b > 0)
std::vector<int> divide_abs(const std::vector<int> &a, const std::vector<int> &b) {
    // Handle trivial cases
    if (compare_abs(a, b) < 0) {
        return {0};
    }

    // Simple algorithm: repeated subtraction
    // This is inefficient but correct for now
    std::vector<int> quotient = {0};
    std::vector<int> remainder = a;

    while (compare_abs(remainder, b) >= 0) {
        remainder = subtract_abs(remainder, b);
        // Increment quotient
        std::vector<int> one = {1};
        quotient = add_abs(quotient, one);
    }

    return quotient;
}

int2048 &int2048::operator/=(const int2048 &other) {
    // Check for division by zero (should not happen according to spec)

    // Handle zero dividend
    if (digits.size() == 1 && digits[0] == 0) {
        // 0 / anything = 0
        is_negative = false;
        return *this;
    }

    // Compare absolute values
    int cmp = compare_abs(digits, other.digits);

    if (cmp < 0) {
        // |this| < |other|
        if (is_negative == other.is_negative) {
            // Same sign: result is 0
            digits = {0};
            is_negative = false;
        } else {
            // Different signs: floor division gives -1
            // Example: 3 / -4 = -1 (floor of -0.75 is -1)
            digits = {1};
            is_negative = true;
        }
        return *this;
    }

    if (cmp == 0) {
        // |this| == |other|
        if (is_negative == other.is_negative) {
            // Same sign: result is 1
            digits = {1};
            is_negative = false;
        } else {
            // Different signs: result is -1
            digits = {1};
            is_negative = true;
        }
        return *this;
    }

    // |this| > |other|, perform division
    bool result_negative = (is_negative != other.is_negative);

    // Save original absolute value
    std::vector<int> abs_this = digits;
    std::vector<int> abs_other = other.digits;

    // Perform division on absolute values
    digits = divide_abs(abs_this, abs_other);
    is_negative = result_negative;

    // For floor division with different signs, if there's a remainder, we need to
    // make the quotient more negative (subtract 1 from the negative number)
    // In terms of absolute value: if quotient is -3 and should be -4, |quotient| goes from 3 to 4
    if (result_negative) {
        // Check if there's a remainder
        // Compute product = this * other (both positive for now)
        std::vector<int> product_digits = multiply_abs(digits, abs_other);

        // Compare product with original absolute value
        if (compare_abs(product_digits, abs_this) != 0) {
            // There's a remainder, need to adjust for floor division
            // Since result is negative, we need quotient = -(quotient_abs + 1)
            std::vector<int> one = {1};
            digits = add_abs(digits, one);
        }
    }

    return *this;
}

int2048 operator/(int2048 a, const int2048 &b) {
    return a /= b;
}

int2048 &int2048::operator%=(const int2048 &other) {
    // x % y = x - (x / y) * y
    int2048 quotient = *this / other;
    int2048 product = quotient * other;
    *this -= product;
    return *this;
}

int2048 operator%(int2048 a, const int2048 &b) {
    return a %= b;
}

std::istream &operator>>(std::istream &is, int2048 &num) {
    std::string s;
    is >> s;
    num.read(s);
    return is;
}

std::ostream &operator<<(std::ostream &os, const int2048 &num) {
    if (num.is_negative && !(num.digits.size() == 1 && num.digits[0] == 0)) {
        os << '-';
    }

    for (int i = num.digits.size() - 1; i >= 0; i--) {
        os << num.digits[i];
    }

    return os;
}

bool operator==(const int2048 &a, const int2048 &b) {
    if (a.is_negative != b.is_negative) return false;
    if (a.digits.size() != b.digits.size()) return false;

    for (size_t i = 0; i < a.digits.size(); i++) {
        if (a.digits[i] != b.digits[i]) return false;
    }

    return true;
}

bool operator!=(const int2048 &a, const int2048 &b) {
    return !(a == b);
}

bool operator<(const int2048 &a, const int2048 &b) {
    if (a.is_negative != b.is_negative) {
        return a.is_negative;
    }

    if (a.is_negative) {
        // Both negative: compare absolute values in reverse
        return compare_abs(a.digits, b.digits) > 0;
    } else {
        // Both positive: compare absolute values normally
        return compare_abs(a.digits, b.digits) < 0;
    }
}

bool operator>(const int2048 &a, const int2048 &b) {
    return b < a;
}

bool operator<=(const int2048 &a, const int2048 &b) {
    return !(a > b);
}

bool operator>=(const int2048 &a, const int2048 &b) {
    return !(a < b);
}

} // namespace sjtu
