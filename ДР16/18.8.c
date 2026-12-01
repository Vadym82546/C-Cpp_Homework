#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <variant>
#include <vector>

using Bound = std::variant<double, std::string>;

class Interval : public std::pair<Bound, Bound> {
private:
    bool left_inc = false; // включно чи ні
    bool right_inc = false;

    struct End {
        int inf_type; // -1: -нескінченність, 0: скінченне число, +1: +нескінченність
        double val;
        bool inc;
    };

    End get_left_end() const {
        if (std::holds_alternative<std::string>(first)) {
            return {-1, 0.0, false};
        }
        return {0, std::get<double>(first), left_inc};
    }

    End get_right_end() const {
        if (std::holds_alternative<std::string>(second)) {
            return {1, 0.0, false};
        }
        return {0, std::get<double>(second), right_inc};
    }

    static bool is_valid(const End& l, const End& r) {
        if (l.inf_type == -1 || r.inf_type == 1) return true;
        if (l.val < r.val) return true;
        if (l.val > r.val) return false;
        return l.inc && r.inc;
    }

    static End max_left(const End& a, const End& b) {
        if (a.inf_type != b.inf_type) return (a.inf_type > b.inf_type) ? a : b;
        if (a.inf_type == -1) return a;
        if (a.val != b.val) return (a.val > b.val) ? a : b;
        return {0, a.val, a.inc && b.inc};
    }

    static End min_left(const End& a, const End& b) {
        if (a.inf_type != b.inf_type) return (a.inf_type < b.inf_type) ? a : b;
        if (a.inf_type == -1) return a;
        if (a.val != b.val) return (a.val < b.val) ? a : b;
        return {0, a.val, a.inc || b.inc};
    }

    static End min_right(const End& a, const End& b) {
        if (a.inf_type != b.inf_type) return (a.inf_type < b.inf_type) ? a : b;
        if (a.inf_type == 1) return a;
        if (a.val != b.val) return (a.val < b.val) ? a : b;
        return {0, a.val, a.inc && b.inc};
    }

    static End max_right(const End& a, const End& b) {
        if (a.inf_type != b.inf_type) return (a.inf_type > b.inf_type) ? a : b;
        if (a.inf_type == 1) return a;
        if (a.val != b.val) return (a.val > b.val) ? a : b;
        return {0, a.val, a.inc || b.inc};
    }

    static Interval from_ends(const End& l, const End& r) {
        Bound b1 = (l.inf_type == -1) ? Bound("-inf") : Bound(l.val);
        Bound b2 = (r.inf_type == 1) ? Bound("+inf") : Bound(r.val);
        return Interval(b1, l.inc, b2, r.inc);
    }

public:
    Interval(Bound left, bool l_inc, Bound right, bool r_inc)
        : std::pair<Bound, Bound>(std::move(left), std::move(right)),
          left_inc(std::holds_alternative<std::string>(first) ? false : l_inc),
          right_inc(std::holds_alternative<std::string>(second) ? false : r_inc) {
        if (!is_valid(get_left_end(), get_right_end())) {
            throw std::invalid_argument("Некоректні межі інтервалу.");
        }
    }

    bool has_common_points(const Interval& other) const {
        End l = max_left(get_left_end(), other.get_left_end());
        End r = min_right(get_right_end(), other.get_right_end());
        return is_valid(l, r);
    }

    Interval intersect(const Interval& other) const {
        End l = max_left(get_left_end(), other.get_left_end());
        End r = min_right(get_right_end(), other.get_right_end());
        if (!is_valid(l, r)) {
            throw std::runtime_error("Інтервали не мають спільних точок для перетину.");
        }
        return from_ends(l, r);
    }

    Interval unite(const Interval& other) const {
        if (!has_common_points(other)) {
            throw std::runtime_error("Інтервали не мають спільних точок для об'єднання.");
        }
        End l = min_left(get_left_end(), other.get_left_end());
        End r = max_right(get_right_end(), other.get_right_end());
        return from_ends(l, r);
    }

    void print() const {
        if (std::holds_alternative<std::string>(first)) {
            std::cout << "(-inf; ";
        } else {
            std::cout << (left_inc ? "[" : "(") << std::get<double>(first) << "; ";
        }

        if (std::holds_alternative<std::string>(second)) {
            std::cout << "+inf)";
        } else {
            std::cout << std::get<double>(second) << (right_inc ? "]" : ")");
        }
    }
};

int main() {
    try {
        std::vector<Interval> intervals = {
            Interval("-inf", false, 10.0, true),
            Interval(0.0, true, "+inf", false),
            Interval(2.0, false, 7.0, true)
        };

        std::cout << "Задані інтервали:\n";
        for (const auto& item : intervals) {
            std::cout << "  ";
            item.print();
            std::cout << "\n";
        }

        std::cout << "\nОб'єднання перших двох інтервалів: ";
        intervals[0].unite(intervals[1]).print();
        std::cout << "\n";

        Interval common = intervals[0];
        for (size_t i = 1; i < intervals.size(); ++i) {
            common = common.intersect(intervals[i]);
        }

        std::cout << "Спільний перетин усіх інтервалів: ";
        common.print();
        std::cout << "\n";
    } catch (const std::exception& e) {
        std::cout << "Помилка: " << e.what() << "\n";
    }

    return 0;
}