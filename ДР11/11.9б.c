#include <fstream>
#include <iostream>

// Допоміжна функція для створення тестового файлу F
void create_sample_file(const std::string& filename) {
    std::ofstream out(filename);
    int sample[] = {5, -2, 8, -9, -1, 3};
    for (int x : sample) {
        out << x << " ";
    }
}

void process_files(const std::string& file_f, const std::string& file_g, const std::string& file_h) {
    std::ifstream in_f(file_f);
    if (!in_f) {
        std::cout << "Не вдалося відкрити файл " << file_f << "\n";
        return;
    }

    int pos_count = 0;
    int neg_count = 0;
    int num = 0;

    while (in_f >> num) {
        if (num > 0) ++pos_count;
        else if (num < 0) ++neg_count;
    }

    if (pos_count != neg_count) {
        std::cout << "Кількість додатних і від'ємних чисел не рівна. Операцію скасовано.\n";
        return;
    }

    in_f.clear();
    in_f.seekg(0);

    std::ofstream out_g(file_g);
    std::ofstream out_h(file_h);

    while (in_f >> num) {
        if (num > 0) out_g << num << " ";
        else if (num < 0) out_h << num << " ";
    }
    out_h.close();

    std::ifstream in_h(file_h);
    while (in_h >> num) {
        out_g << num << " ";
    }

    std::cout << "Дані успішно переписано у файл " << file_g << "\n";
}

int main() {
    create_sample_file("F.txt");
    process_files("F.txt", "G.txt", "H.txt");
    return 0;
}