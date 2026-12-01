#include <iostream>

struct Point {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
};

struct Box {
    Point min_pt;
    Point max_pt;
};

void input(Box& b) {
    std::cout << "Точка 1 (x y z): ";
    std::cin >> b.min_pt.x >> b.min_pt.y >> b.min_pt.z;

    std::cout << "Точка 2 (x y z): ";
    std::cin >> b.max_pt.x >> b.max_pt.y >> b.max_pt.z;
}

void print(const Box& b) {
    std::cout << "Паралеліпипед: ("
              << b.min_pt.x << ", " << b.min_pt.y << ", " << b.min_pt.z << ") - ("
              << b.max_pt.x << ", " << b.max_pt.y << ", " << b.max_pt.z << ")\n";
}

int main() {
    Box box;
    input(box);
    print(box);
    return 0;
}