#include <cmath>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <vector>

double calculateMeanDeviation(const std::vector<double>& arr) {
    if (arr.empty()) {
        return 0.0;
    }

    const double sum = std::accumulate(arr.begin(), arr.end(), 0.0);
    const double mean = sum / static_cast<double>(arr.size());

    double deviationSum = 0.0;
    for (double x : arr) {
        deviationSum += std::abs(x - mean);
    }

    return deviationSum / static_cast<double>(arr.size());
}

int main() {
    int n = 0;
    if (!(std::cin >> n) || n <= 0) {
        std::cerr << "Помилка: N має бути натуральним числом.\n";
        return 1;
    }

    std::vector<double> a(n);
    for (int i = 0; i < n; ++i) {
        if (!(std::cin >> a[i])) {
            std::cerr << "Помилка введення елемента масиву.\n";
            return 1;
        }
    }

    const double result = calculateMeanDeviation(a);
    std::cout << std::fixed << std::setprecision(4);
    std::cout << "Середнє відхилення масиву: " << result << '\n';

    return 0;
}