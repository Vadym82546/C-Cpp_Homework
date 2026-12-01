#include <iostream>
#include <fstream>
#include <string>
#include <stack>

bool checkTags(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Не вдалося відкрити файл.\n";
        return false;
    }

    std::string text((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    std::stack<std::string> tags;
    bool valid = true;

    std::cout << "Знайдені теги:\n";
    size_t pos = 0;

    while ((pos = text.find('<', pos)) != std::string::npos) {
        size_t end = text.find('>', pos);
        if (end == std::string::npos) break;

        std::string tag = text.substr(pos, end - pos + 1);
        std::cout << tag << '\n';

        if (tag.size() > 2 && tag[1] == '/') {
            std::string name = tag.substr(2, tag.size() - 3);
            if (tags.empty() || tags.top() != name) {
                valid = false;
            } else {
                tags.pop();
            }
        } else if (tag.size() > 2) {
            std::string name = tag.substr(1, tag.size() - 2);
            tags.push(name);
        }

        pos = end + 1;
    }

    return valid && tags.empty();
}

int main() {
    std::string filename;
    std::cout << "Введіть назву файлу: ";
    std::cin >> filename;

    if (checkTags(filename)) {
        std::cout << "Усі теги мають відповідний обернений тег.\n";
    } else {
        std::cout << "Не всі теги мають відповідний обернений тег.\n";
    }

    return 0;
}