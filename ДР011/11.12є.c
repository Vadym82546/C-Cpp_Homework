#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

struct Toy {
    char name[50]{};
    double price = 0.0;
    int min_age = 0;
    int max_age = 0;
};

// Допоміжна функція для створення вхідного бінарного файлу
void create_sample_toys(const std::string& filename) {
    std::vector<Toy> toys(3);

    std::strncpy(toys[0].name, "м'яч", sizeof(toys[0].name) - 1);
    toys[0].price = 150.0;
    toys[0].min_age = 2;
    toys[0].max_age = 5;

    std::strncpy(toys[1].name, "конструктор", sizeof(toys[1].name) - 1);
    toys[1].price = 450.0;
    toys[1].min_age = 6;
    toys[1].max_age = 12;

    std::strncpy(toys[2].name, "лялька", sizeof(toys[2].name) - 1);
    toys[2].price = 300.0;
    toys[2].min_age = 3;
    toys[2].max_age = 8;

    std::ofstream out(filename, std::ios::binary);
    for (const auto& t : toys) {
        out.write(reinterpret_cast<const char*>(&t), sizeof(Toy));
    }
}

void find_constructor(const std::string& in_file, const std::string& out_file, double y, int x) {
    std::ifstream in(in_file, std::ios::binary);
    if (!in) {
        std::cout << "Не вдалося відкрити вхідний файл.\n";
        return;
    }

    std::ofstream out(out_file, std::ios::binary);
    Toy t;
    bool found = false;

    while (in.read(reinterpret_cast<char*>(&t), sizeof(Toy))) {
        if (std::string(t.name) == "конструктор" &&
            t.price == y &&
            t.min_age == x &&
            t.max_age == 12) {
            
            found = true;
            out.write(reinterpret_cast<const char*>(&t), sizeof(Toy));
            std::cout << "Знайдено: " << t.name
                      << ", ціна: " << t.price << " грн"
                      << ", вік: від " << t.min_age << " до " << t.max_age << " років\n";
        }
    }

    if (!found) {
        const char msg[] = "Такого конструктора немає у файлі.";
        out.write(msg, sizeof(msg));
        std::cout << msg << "\n";
    }
}

int main() {
    create_sample_toys("toys.bin");

    double y = 0.0;
    int x = 0;
    std::cout << "Введіть ціну Y (грн): ";
    std::cin >> y;
    std::cout << "Введіть початковий вік x: ";
    std::cin >> x;

    find_constructor("toys.bin", "result.bin", y, x);
    return 0;
}