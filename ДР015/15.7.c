#include <cmath>
#include <iostream>

class Triangle {
private:
    double left_side;
    double right_side;
    double top_angle_deg;

    static constexpr double PI = 3.14159265358979323846;

    double to_rad(double deg) const {
        return deg * PI / 180.0;
    }

    double to_deg(double rad) const {
        return rad * 180.0 / PI;
    }

public:
    Triangle(double left, double right, double top_angle)
        : left_side(left), right_side(right), top_angle_deg(top_angle) {}

    double get_left_side() const {
        return left_side;
    }

    double get_right_side() const {
        return right_side;
    }

    double get_base() const {
        double gamma = to_rad(top_angle_deg);
        return std::sqrt(left_side * left_side + right_side * right_side -
                         2.0 * left_side * right_side * std::cos(gamma));
    }

    double get_top_angle() const {
        return top_angle_deg;
    }

    double get_left_angle() const {
        double c = get_base();
        double cos_alpha = (left_side * left_side + c * c - right_side * right_side) /
                           (2.0 * left_side * c);
        return to_deg(std::acos(cos_alpha));
    }

    double get_right_angle() const {
        return 180.0 - top_angle_deg - get_left_angle();
    }

    double get_perimeter() const {
        return left_side + right_side + get_base();
    }

    double get_area() const {
        return 0.5 * left_side * right_side * std::sin(to_rad(top_angle_deg));
    }
};

int main() {
    double a = 0.0;
    double b = 0.0;
    double angle = 0.0;

    std::cout << "Введіть довжину лівої бічної сторони: ";
    std::cin >> a;
    std::cout << "Введіть довжину правої бічної сторони: ";
    std::cin >> b;
    std::cout << "Введіть верхній кут (у градусах): ";
    std::cin >> angle;

    if (a <= 0.0 || b <= 0.0 || angle <= 0.0 || angle >= 180.0) {
        std::cout << "Помилка: некоректні параметри трикутника.\n";
        return 0;
    }

    Triangle t(a, b, angle);

    std::cout << "\nСторони:\n"
              << "  ліва бічна:  " << t.get_left_side() << "\n"
              << "  права бічна: " << t.get_right_side() << "\n"
              << "  основа:      " << t.get_base() << "\n";

    std::cout << "Кути (у градусах):\n"
              << "  верхній:     " << t.get_top_angle() << "\n"
              << "  лівий:       " << t.get_left_angle() << "\n"
              << "  правий:      " << t.get_right_angle() << "\n";

    std::cout << "Периметр: " << t.get_perimeter() << "\n";
    std::cout << "Площа:    " << t.get_area() << "\n";

    return 0;
}