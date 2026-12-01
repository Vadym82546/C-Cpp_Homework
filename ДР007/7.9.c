#include <algorithm>
#include <iomanip>
#include <iostream>
#include <optional>
#include <vector>

std::optional<double> calculateExpression9d(const std::vector<double>& a) {
    if (a.size() < 2) {
        return std::nullopt;
    }

    double maxOddPos = a[0];
    for (std::size_t i = 2; i < a.size(); i += 2) {
        maxOddPos = std::max(maxOddPos, a[i]);
    }

    double minEvenPos = a[1];
    for (std::size_t i = 3; i < a.size(); i += 2) {
        minEvenPos = std::min(minEvenPos, a[i]);
    }

    return minEvenPos + maxOddPos;
}

int main() {
    int n = 0;
    std::cout << "Введіть натуральне число n: ";
    if (!(std::cin >> n) || n <= 0) {
        std::cerr << "Помилка: n має бути натуральним числом (n >= 1).\n";
        return 1;
    }

    std::vector<double> a(n);
    std::cout << "Введіть " << n << " дійсних чисел (a_1 ... a_n): ";
    for (int i = 0; i < n; ++i) {
        if (!(std::cin >> a[i])) {
            std::cerr << "Помилка введення числа.\n";
            return 1;
        }
    }

    if (const auto result = calculateExpression9d(a); result.has_value()) {
        std::cout << std::fixed << std::setprecision(4);
        std::cout << "min(a_2, a_4, ...) + max(a_1, a_3, ...) = " << *result << '\n';
    } else {
        std::cout << "Для n = 1 не існує елементів на парних позиціях (a_2, a_4, ...).\n";
    }

    return 0;
}