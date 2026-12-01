#include <iomanip>
#include <iostream>
#include <utility>
#include <vector>

using Matrix = std::vector<std::vector<double>>;

void swapMinMaxColumns(Matrix& matrix) {
    if (matrix.empty() || matrix[0].empty()) {
        return;
    }

    const std::size_t rows = matrix.size();
    const std::size_t cols = matrix[0].size();

    double minVal = matrix[0][0];
    double maxVal = matrix[0][0];
    std::size_t minCol = 0;
    std::size_t maxCol = 0;

    for (std::size_t i = 0; i < rows; ++i) {
        for (std::size_t j = 0; j < cols; ++j) {
            if (matrix[i][j] < minVal) {
                minVal = matrix[i][j];
                minCol = j;
            }
            if (matrix[i][j] > maxVal) {
                maxVal = matrix[i][j];
                maxCol = j;
            }
        }
    }

    if (minCol != maxCol) {
        for (std::size_t i = 0; i < rows; ++i) {
            std::swap(matrix[i][minCol], matrix[i][maxCol]);
        }
    }
}

void printMatrix(const Matrix& matrix) {
    for (const auto& row : matrix) {
        for (double val : row) {
            std::cout << std::setw(8) << val;
        }
        std::cout << '\n';
    }
}

int main() {
    int n = 0;
    int m = 0;

    std::cout << "Введіть кількість рядків (n) та стовпців (m): ";
    if (!(std::cin >> n >> m) || n <= 0 || m <= 0) {
        std::cerr << "Помилка: розміри матриці мають бути натуральними числами.\n";
        return 1;
    }

    Matrix matrix(n, std::vector<double>(m));
    std::cout << "Введіть елементи матриці (" << n << "x" << m << "):\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (!(std::cin >> matrix[i][j])) {
                std::cerr << "Помилка введення елемента матриці.\n";
                return 1;
            }
        }
    }

    swapMinMaxColumns(matrix);

    std::cout << "\nМатриця після обміну стовпців:\n";
    printMatrix(matrix);

    return 0;
}