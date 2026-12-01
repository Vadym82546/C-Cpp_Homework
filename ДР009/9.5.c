#include <cmath>
#include <iomanip>
#include <iostream>
#include <optional>
#include <utility>
#include <vector>

struct MatrixMetrics {
    int rank;
    std::optional<double> determinant;
};

int** allocateAndInputMatrix(int rows, int cols) {
    int** matrix = new int*[rows];
    for (int i = 0; i < rows; ++i) {
        matrix[i] = new int[cols];
    }

    std::cout << "Введіть елементи матриці (" << rows << "x" << cols << "):\n";
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            while (!(std::cin >> matrix[i][j])) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Помилка вводу. Повторіть елемент [" << i << "][" << j << "]: ";
            }
        }
    }
    return matrix;
}

void freeMatrix(int**& matrix, int rows) {
    if (matrix == nullptr) {
        return;
    }
    for (int i = 0; i < rows; ++i) {
        delete[] matrix[i];
    }
    delete[] matrix;
    matrix = nullptr;
}

void printMatrix(int* const* matrix, int rows, int cols) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            std::cout << std::setw(6) << matrix[i][j];
        }
        std::cout << '\n';
    }
}

MatrixMetrics calculateRankAndDeterminant(int* const* matrix, int rows, int cols) {
    constexpr double EPS = 1e-9;
    std::vector<std::vector<double>> a(rows, std::vector<double>(cols));

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            a[i][j] = static_cast<double>(matrix[i][j]);
        }
    }

    int rank = 0;
    double det = 1.0;
    bool isSquare = (rows == cols);

    for (int col = 0; col < cols && rank < rows; ++col) {
        int pivotRow = rank;
        for (int i = rank + 1; i < rows; ++i) {
            if (std::abs(a[i][col]) > std::abs(a[pivotRow][col])) {
                pivotRow = i;
            }
        }

        if (std::abs(a[pivotRow][col]) < EPS) {
            if (isSquare) {
                det = 0.0;
            }
            continue;
        }

        if (pivotRow != rank) {
            std::swap(a[pivotRow], a[rank]);
            if (isSquare) {
                det = -det;
            }
        }

        if (isSquare) {
            det *= a[rank][col];
        }

        for (int i = rank + 1; i < rows; ++i) {
            const double factor = a[i][col] / a[rank][col];
            for (int j = col; j < cols; ++j) {
                a[i][j] -= factor * a[rank][j];
            }
        }
        ++rank;
    }

    if (isSquare && rank < rows) {
        det = 0.0;
    }

    return {
        rank,
        isSquare ? std::optional<double>(det) : std::nullopt
    };
}

int main() {
    int rows = 0;
    int cols = 0;

    std::cout << "Введіть кількість рядків та стовпців матриці: ";
    if (!(std::cin >> rows >> cols) || rows <= 0 || cols <= 0) {
        std::cerr << "Помилка: розмірності мають бути натуральними числами.\n";
        return 1;
    }

    int** matrix = allocateAndInputMatrix(rows, cols);

    std::cout << "\nВведена матриця:\n";
    printMatrix(matrix, rows, cols);

    const auto [rank, determinant] = calculateRankAndDeterminant(matrix, rows, cols);

    std::cout << "\nРанг матриці: " << rank << '\n';
    if (determinant.has_value()) {
        const double cleanDet = (std::abs(*determinant) < 1e-9) ? 0.0 : *determinant;
        std::cout << std::fixed << std::setprecision(4);
        std::cout << "Детермінант матриці: " << cleanDet << '\n';
    } else {
        std::cout << "Детермінант матриці: не існує (матриця не квадратна).\n";
    }

    freeMatrix(matrix, rows);
    return 0;
}