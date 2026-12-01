#include <iomanip>
#include <iostream>
#include <random>

double** allocateMatrix(int rows, int cols) {
    double** matrix = new double*[rows];
    for (int i = 0; i < rows; ++i) {
        matrix[i] = new double[cols]{};
    }
    return matrix;
}

void freeMatrix(double**& matrix, int rows) {
    if (matrix == nullptr) {
        return;
    }
    for (int i = 0; i < rows; ++i) {
        delete[] matrix[i];
    }
    delete[] matrix;
    matrix = nullptr;
}

void fillFromConsole(double** matrix, int rows, int cols, int colOffset = 0) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            while (!(std::cin >> matrix[i][colOffset + j])) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Помилка вводу. Повторіть елемент [" << i << "][" << (colOffset + j) << "]: ";
            }
        }
    }
}

void fillRandom(double** matrix, int rows, int cols, int colOffset = 0) {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<double> dist(-50.0, 50.0);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            matrix[i][colOffset + j] = dist(gen);
        }
    }
}

void printMatrix(double* const* matrix, int rows, int cols) {
    std::cout << std::fixed << std::setprecision(2);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            std::cout << std::setw(9) << matrix[i][j];
        }
        std::cout << '\n';
    }
}

void prependColumns(double**& matrix, int rows, int& cols, int k, bool randomFill) {
    if (k == 0) {
        return;
    }

    const int newCols = cols + k;
    double** newMatrix = allocateMatrix(rows, newCols);

    if (randomFill) {
        fillRandom(newMatrix, rows, k, 0);
    } else {
        std::cout << "Введіть елементи для " << k << " нових стовпців (" << rows << "x" << k << "):\n";
        fillFromConsole(newMatrix, rows, k, 0);
    }

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            newMatrix[i][k + j] = matrix[i][j];
        }
    }

    freeMatrix(matrix, rows);
    matrix = newMatrix;
    cols = newCols;
}

int main() {
    int n = 0;
    int m = 0;

    std::cout << "Введіть розміри матриці N та M: ";
    if (!(std::cin >> n >> m) || n <= 0 || m <= 0) {
        std::cerr << "Помилка: N та M мають бути натуральними числами.\n";
        return 1;
    }

    int mode = 0;
    std::cout << "Оберіть спосіб заповнення (1 — випадкові числа, 2 — з консолі): ";
    if (!(std::cin >> mode) || (mode != 1 && mode != 2)) {
        std::cerr << "Помилка: оберіть 1 або 2.\n";
        return 1;
    }

    const bool useRandom = (mode == 1);
    double** matrix = allocateMatrix(n, m);

    if (useRandom) {
        fillRandom(matrix, n, m);
    } else {
        std::cout << "Введіть елементи матриці (" << n << "x" << m << "):\n";
        fillFromConsole(matrix, n, m);
    }

    std::cout << "\nПочаткова матриця (" << n << "x" << m << "):\n";
    printMatrix(matrix, n, m);

    int k = 0;
    std::cout << "\nСкільки стовпців (k >= 0) додати на початок матриці? ";
    if (!(std::cin >> k) || k < 0) {
        std::cerr << "Помилка: k має бути невід'ємним цілим числом.\n";
        freeMatrix(matrix, n);
        return 1;
    }

    prependColumns(matrix, n, m, k, useRandom);

    std::cout << "\nОновлена матриця (" << n << "x" << m << "):\n";
    printMatrix(matrix, n, m);

    freeMatrix(matrix, n);
    return 0;
}