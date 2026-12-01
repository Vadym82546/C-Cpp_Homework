#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Student {
    std::string last_name;
    std::string first_name;
    std::string middle_name;
    std::string gender;
    int age = 0;
    int course = 1;
};

std::string first_letter(const std::string& s) {
    if (s.empty()) return "";
    size_t len = (static_cast<unsigned char>(s[0]) >= 0xC0) ? 2 : 1;
    return s.substr(0, std::min(len, s.size()));
}

void print_popular_names(const std::vector<Student>& students) {
    std::map<std::string, int> male_count;
    std::map<std::string, int> female_count;
    int max_male = 0;
    int max_female = 0;

    for (const auto& s : students) {
        if (s.gender == "Ч" || s.gender == "M") {
            max_male = std::max(max_male, ++male_count[s.first_name]);
        } else if (s.gender == "Ж" || s.gender == "F") {
            max_female = std::max(max_female, ++female_count[s.first_name]);
        }
    }

    std::cout << "Найпоширені чоловічі імена: ";
    for (const auto& [name, count] : male_count) {
        if (count == max_male) std::cout << name << " ";
    }
    std::cout << "\n";

    std::cout << "Найпоширені жіночі імена: ";
    for (const auto& [name, count] : female_count) {
        if (count == max_female) std::cout << name << " ";
    }
    std::cout << "\n";
}

void print_popular_age_students(const std::vector<Student>& students) {
    std::map<int, int> age_count;
    int max_count = 0;

    for (const auto& s : students) {
        max_count = std::max(max_count, ++age_count[s.age]);
    }

    std::cout << "Студенти найпоширенішого віку:\n";
    for (const auto& s : students) {
        if (age_count[s.age] == max_count) {
            std::cout << s.last_name << " "
                      << first_letter(s.first_name) << "."
                      << first_letter(s.middle_name) << ". ("
                      << s.age << " років)\n";
        }
    }
}

int main() {
    int n = 0;
    std::cout << "Введіть кількість студентів: ";
    std::cin >> n;

    std::vector<Student> students(n);
    for (int i = 0; i < n; ++i) {
        std::cout << "Студент " << i + 1
                  << " (Прізвище Ім'я Побатькові Стать[Ч/Ж] Вік Курс): ";
        std::cin >> students[i].last_name
                 >> students[i].first_name
                 >> students[i].middle_name
                 >> students[i].gender
                 >> students[i].age
                 >> students[i].course;
    }

    std::cout << "\n";
    print_popular_names(students);
    std::cout << "\n";
    print_popular_age_students(students);

    return 0;
}