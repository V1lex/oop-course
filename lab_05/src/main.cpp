#include "Tree.h"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

void clear_input() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool read_int(const char* message, int& value) {
    std::cout << message;
    if (!(std::cin >> value)) {
        if (!std::cin.eof()) {
            clear_input();
            std::cout << "Ошибка: введите целое число\n";
        }
        return false;
    }
    clear_input();
    return true;
}

bool read_flow(std::size_t& flow) {
    std::cout << "Пассажиропоток: ";
    std::string input;
    if (!std::getline(std::cin, input)) {
        return false;
    }
    if (input.empty() || input[0] == '-') {
        std::cout << "Ошибка: введите неотрицательное целое число\n";
        return false;
    }
    try {
        std::size_t end = 0;
        const unsigned long long value = std::stoull(input, &end);
        if (end != input.size() ||
            value > std::numeric_limits<std::size_t>::max()) {
            std::cout << "Ошибка: введите неотрицательное целое число\n";
            return false;
        }
        flow = static_cast<std::size_t>(value);
    } catch (const std::invalid_argument&) {
        std::cout << "Ошибка: введите неотрицательное целое число\n";
        return false;
    } catch (const std::out_of_range&) {
        std::cout << "Ошибка: слишком большое число\n";
        return false;
    }
    return true;
}

bool read_text(const char* message, std::string& value) {
    std::cout << message;
    if (!std::getline(std::cin, value)) {
        return false;
    }
    if (value.empty()) {
        std::cout << "Ошибка: строка не должна быть пустой\n";
        return false;
    }
    return true;
}

void print_selection(const Selection& selection) {
    std::cout << "Количество ссылок: " << selection.size() << '\n';
    for (std::size_t i = 0; i < selection.size(); ++i) {
        if (auto station = selection[i].lock()) {
            std::cout << *station << '\n';
        } else {
            std::cout << "[запись удалена]\n";
        }
    }
}

void print_menu() {
    std::cout << "\n1. Добавить станцию\n"
              << "2. Удалить станцию по пассажиропотоку\n"
              << "3. Найти станцию по пассажиропотоку\n"
              << "4. Показать все станции по возрастанию потока\n"
              << "5. Показать все станции по убыванию потока\n"
              << "6. Создать массив по линии\n"
              << "7. Показать сохранённый массив\n"
              << "8. Размер и высота дерева\n"
              << "0. Выход\n";
}

int main() {
    Tree tree;
    Selection selection;
    bool has_selection = false;

    while (!std::cin.eof()) {
        print_menu();
        int choice = 0;
        if (!read_int("Ваш выбор: ", choice)) {
            continue;
        }
        if (choice == 0) {
            return 0;
        }
        if (choice == 1) {
            std::string name;
            std::string line;
            std::size_t flow = 0;
            if (!read_text("Название станции: ", name) || !read_text("Линия: ", line) ||
                !read_flow(flow)) {
                continue;
            }
            if (tree.insert(Station(name, line, flow))) {
                std::cout << "Станция добавлена\n";
            } else {
                std::cout << "Станция с таким пассажиропотоком уже есть\n";
            }
        } else if (choice == 2 || choice == 3) {
            std::size_t flow = 0;
            if (!read_flow(flow)) {
                continue;
            }
            Station key("", "", flow);
            if (choice == 2) {
                std::cout << (tree.remove(key) ? "Станция удалена\n" : "Станция не найдена\n");
            } else if (auto station = tree.find(key).lock()) {
                std::cout << *station << '\n';
            } else {
                std::cout << "Станция не найдена\n";
            }
        } else if (choice == 4 || choice == 5) {
            AllSelector all;
            if (choice == 4) {
                print_selection(tree.select(all));
            } else {
                print_selection(tree.select_reverse(all));
            }
        } else if (choice == 6) {
            std::string line;
            if (!read_text("Линия: ", line)) {
                continue;
            }
            LineSelector selector(line);
            selection = tree.select(selector);
            has_selection = true;
            print_selection(selection);
        } else if (choice == 7) {
            if (has_selection) {
                print_selection(selection);
            } else {
                std::cout << "Сначала создайте массив выборки\n";
            }
        } else if (choice == 8) {
            std::cout << "Количество станций: " << tree.size() << '\n'
                      << "Высота дерева: " << tree.height() << '\n';
        } else {
            std::cout << "Ошибка: такого пункта меню нет\n";
        }
    }
}
