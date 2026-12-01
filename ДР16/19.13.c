#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <vector>

using UCHAR = unsigned char;

int to_digit(UCHAR ch, int base) {
    int val = -1;
    if (ch < base) {
        val = static_cast<int>(ch);
    } else if (ch >= '0' && ch <= '9') {
        val = ch - '0';
    } else if (ch >= 'A' && ch <= 'Z') {
        val = ch - 'A' + 10;
    } else if (ch >= 'a' && ch <= 'z') {
        val = ch - 'a' + 10;
    }

    if (val < 0 || val >= base) {
        throw std::invalid_argument("Некоректна цифра для вказаної системи числення.");
    }
    return val;
}

std::vector<int> convert_base(const std::vector<UCHAR>& num, int base_from, int base_to) {
    std::vector<int> res = {0};
    for (UCHAR ch : num) {
        int carry = to_digit(ch, base_from);
        for (int i = static_cast<int>(res.size()) - 1; i >= 0; --i) {
            int cur = res[i] * base_from + carry;
            res[i] = cur % base_to;
            carry = cur / base_to;
        }
        while (carry > 0) {
            res.insert(res.begin(), carry % base_to);
            carry /= base_to;
        }
    }
    return res;
}

std::vector<int> addition(const std::vector<UCHAR>& A, int baseA,
                          const std::vector<UCHAR>& B, int baseB,
                          int baseResult) {
    if (baseA < 2 || baseB < 2 || baseResult < 2) {
        throw std::invalid_argument("Основа системи числення має бути не меншою за 2.");
    }

    std::vector<int> a = convert_base(A, baseA, baseResult);
    std::vector<int> b = convert_base(B, baseB, baseResult);

    int i = static_cast<int>(a.size()) - 1;
    int j = static_cast<int>(b.size()) - 1;
    int carry = 0;
    std::vector<int> sum;

    while (i >= 0 || j >= 0 || carry > 0) {
        int cur = carry;
        if (i >= 0) cur += a[i--];
        if (j >= 0) cur += b[j--];
        sum.push_back(cur % baseResult);
        carry = cur / baseResult;
    }

    std::reverse(sum.begin(), sum.end());
    return sum;
}

int main() {
    // 1A (у 16-ковій = 26) + 1011 (у 2-ковій = 11) = 37 (у 8-ковій = 45)
    std::vector<UCHAR> a = {'1', 'A'};
    std::vector<UCHAR> b = {1, 0, 1, 1};

    std::vector<int> res = addition(a, 16, b, 2, 8);

    std::cout << "Результат додавання (цифри у 8-ковій системі): ";
    for (int d : res) {
        std::cout << d << " ";
    }
    std::cout << "\n";

    return 0;
}