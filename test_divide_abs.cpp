#include <iostream>
#include <vector>
#include <algorithm>

// Copy the helper functions from int2048.cpp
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

    // Remove leading zeros
    while (result.size() > 1 && result.back() == 0) {
        result.pop_back();
    }

    return result;
}

std::vector<int> divide_abs(const std::vector<int> &a, const std::vector<int> &b) {
    // Handle trivial cases
    if (compare_abs(a, b) < 0) {
        return {0};
    }

    // Schoolbook long division algorithm
    std::vector<int> a_normal(a.rbegin(), a.rend()); // Most significant digit first
    std::vector<int> b_normal(b.rbegin(), b.rend());
    std::vector<int> result(a.size(), 0); // Result digits (most significant first)
    std::vector<int> current;

    for (size_t i = 0; i < a_normal.size(); i++) {
        current.push_back(a_normal[i]);
        // Remove leading zeros
        while (current.size() > 1 && current.back() == 0) {
            current.pop_back();
        }

        // Find quotient digit using binary search (0-9)
        int low = 0, high = 9;
        int best = 0;

        while (low <= high) {
            int mid = (low + high) / 2;

            // Multiply b by mid
            std::vector<int> product;
            if (mid == 0) {
                product = {0};
            } else {
                product = b_normal;
                for (int k = 1; k < mid; k++) {
                    product = add_abs(product, b_normal);
                }
            }

            if (compare_abs(current, product) >= 0) {
                best = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        result[i] = best;

        // Subtract best * b from current
        if (best > 0) {
            std::vector<int> product = b_normal;
            for (int k = 1; k < best; k++) {
                product = add_abs(product, b_normal);
            }
            current = subtract_abs(current, product);
        }
    }

    // Convert result back to LSB first format
    std::reverse(result.begin(), result.end());
    // Remove leading zeros
    while (result.size() > 1 && result.back() == 0) {
        result.pop_back();
    }

    return result;
}

int main() {
    // Test 10 / 3
    // 10 in LSB first: [0, 1]
    // 3 in LSB first: [3]
    std::vector<int> a = {0, 1};
    std::vector<int> b = {3};

    std::vector<int> result = divide_abs(a, b);

    std::cout << "10 / 3 = ";
    // Print in normal order
    for (int i = result.size() - 1; i >= 0; i--) {
        std::cout << result[i];
    }
    std::cout << std::endl;

    // Test 100 / 25
    // 100 = [0, 0, 1]
    // 25 = [5, 2]
    std::vector<int> c = {0, 0, 1};
    std::vector<int> d = {5, 2};

    result = divide_abs(c, d);

    std::cout << "100 / 25 = ";
    for (int i = result.size() - 1; i >= 0; i--) {
        std::cout << result[i];
    }
    std::cout << std::endl;

    return 0;
}