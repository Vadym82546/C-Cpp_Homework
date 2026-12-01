#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cmath>
#include <iomanip>

int main() {
    std::cout << "Введіть дійсні числа через кому: ";
    std::string line;
    std::getline(std::cin, line);

    std::vector<double> nums;
    std::stringstream ss(line);
    std::string part;

    while (std::getline(ss, part, ',') && nums.size() < 1000) {
        if (!part.empty()) {
            nums.push_back(std::stod(part));
        }
    }

    for (double x : nums) {
        if (x <= 0) {
            std::cout << "None\n";
        } else {
            double res = std::log(x);
            std::cout << "Наукове: " << std::setw(5) << std::scientific << res
                      << " | Десяткове: " << std::setw(5) << std::fixed << res << '\n';
        }
    }

    return 0;
}