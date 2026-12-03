#include "Campus.h"

#include <iostream>
#include <iterator>
#include <limits>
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

bool read_name(std::string& name) {
    std::cout << "Название или имя: ";
    if (!std::getline(std::cin, name)) {
        return false;
    }
    if (name.empty()) {
        std::cout << "Ошибка: строка не должна быть пустой\n";
        return false;
    }
    return true;
}

void print_room(const Room& room) {
    std::cout << "ID: " << room.id() << ", общежитие: " << room.dormitory() << ", этаж: " << room.floor()
              << ", номер: " << room.number() << ", тип: " << room.type() << ", цена: " << room.price() << '\n';
}

void print_rooms(const std::vector<const Room*>& rooms) {
    std::cout << "Количество комнат: " << rooms.size() << '\n';
    for (const Room* room : rooms) {
        print_room(*room);
    }
}

bool read_room_type(const Campus& campus, std::string& type) {
    int number = 1;
    for (const auto& p : campus.room_types()) {
        std::cout << number++ << ". " << p.first << '\n';
    }
    int choice = 0;
    if (!read_int("Тип комнаты: ", choice)) {
        return false;
    }
    if (choice < 1 || static_cast<std::size_t>(choice) > campus.room_types().size()) {
        std::cout << "Ошибка: такого типа нет\n";
        return false;
    }
    auto it = campus.room_types().begin();
    std::advance(it, choice - 1);
    type = it->first;
    return true;
}

const RoomCriterion* read_criterion(const Campus& campus, int& value) {
    const auto& criteria = campus.criteria();
    for (std::size_t i = 0; i < criteria.size(); ++i) {
        std::cout << i + 1 << ". " << criteria[i]->name() << '\n';
    }
    int choice = 0;
    if (!read_int("Критерий: ", choice)) {
        return nullptr;
    }
    if (choice < 1 || static_cast<std::size_t>(choice) > criteria.size()) {
        std::cout << "Ошибка: такого критерия нет\n";
        return nullptr;
    }
    if (!read_int("Значение: ", value)) {
        return nullptr;
    }
    return criteria[static_cast<std::size_t>(choice - 1)].get();
}

void dormitory_menu(Campus& campus) {
    std::cout << "1. Добавить  2. Изменить  3. Удалить  4. Найти  5. Показать все\n";
    int choice = 0;
    if (!read_int("Ваш выбор: ", choice)) {
        return;
    }
    auto commands = campus.commands();
    auto queries = campus.queries();
    if (choice == 5) {
        for (const auto& p : queries.dormitories()) {
            std::cout << p.second.id << ". " << p.second.name << ", базовый тариф: " << p.second.base_price << '\n';
        }
        return;
    }
    if (choice < 1 || choice > 4) {
        std::cout << "Ошибка: такого пункта нет\n";
        return;
    }
    int id = 0;
    if (!read_int("ID общежития: ", id)) {
        return;
    }
    if (choice == 4) {
        const Dormitory* dormitory = queries.find_dormitory(id);
        if (dormitory) {
            std::cout << dormitory->id << ". " << dormitory->name << ", базовый тариф: " << dormitory->base_price << '\n';
        } else {
            std::cout << "Общежитие не найдено\n";
        }
    } else if (choice == 3) {
        std::cout << (commands.remove_dormitory(id) ? "Общежитие удалено\n"
                                                    : "Удаление невозможно: запись не найдена или содержит комнаты\n");
    } else {
        std::string name;
        int base_price = 0;
        if (!read_name(name) || !read_int("Базовый тариф: ", base_price)) {
            return;
        }
        bool success = choice == 1 ? commands.add_dormitory(id, name, base_price)
                                   : commands.update_dormitory(id, name, base_price);
        std::cout << (success ? "Сохранено\n" : "Не удалось сохранить\n");
    }
}

void room_menu(Campus& campus) {
    std::cout << "1. Добавить  2. Изменить  3. Удалить  4. Найти  5. Показать все\n";
    int choice = 0;
    if (!read_int("Ваш выбор: ", choice)) {
        return;
    }
    auto commands = campus.commands();
    auto queries = campus.queries();
    if (choice == 5) {
        for (const auto& p : queries.rooms()) {
            print_room(*p.second);
        }
        return;
    }
    if (choice < 1 || choice > 4) {
        std::cout << "Ошибка: такого пункта нет\n";
        return;
    }
    int id = 0;
    if (!read_int("ID комнаты: ", id)) {
        return;
    }
    if (choice == 4) {
        const Room* room = queries.find_room(id);
        if (room) {
            print_room(*room);
        } else {
            std::cout << "Комната не найдена\n";
        }
    } else if (choice == 3) {
        std::cout << (commands.remove_room(id)
                          ? "Комната удалена\n"
                          : "Удаление невозможно: запись не найдена или в комнате живут студенты\n");
    } else {
        std::string type;
        int dormitory = 0;
        int floor = 0;
        int number = 0;
        if (!read_room_type(campus, type) || !read_int("ID общежития: ", dormitory) || !read_int("Этаж: ", floor) ||
            !read_int("Номер комнаты: ", number)) {
            return;
        }
        bool success = choice == 1 ? commands.add_room(type, id, dormitory, floor, number)
                                   : commands.update_room(type, id, dormitory, floor, number);
        std::cout << (success ? "Сохранено\n" : "Не удалось сохранить: проверьте данные и номера\n");
    }
}

void student_menu(Campus& campus) {
    std::cout << "1. Добавить  2. Изменить  3. Удалить  4. Найти  5. Показать все\n";
    int choice = 0;
    if (!read_int("Ваш выбор: ", choice)) {
        return;
    }
    auto commands = campus.commands();
    auto queries = campus.queries();
    if (choice == 5) {
        for (const auto& p : queries.students()) {
            const Student& student = p.second;
            std::cout << student.id << ". " << student.name << ", комната: " << student.room_id << '\n';
        }
        return;
    }
    if (choice < 1 || choice > 4) {
        std::cout << "Ошибка: такого пункта нет\n";
        return;
    }
    int id = 0;
    if (!read_int("ID студента: ", id)) {
        return;
    }
    if (choice == 4) {
        const Student* student = queries.find_student(id);
        if (student) {
            std::cout << student->id << ". " << student->name << ", комната: " << student->room_id << '\n';
        } else {
            std::cout << "Студент не найден\n";
        }
    } else if (choice == 3) {
        std::cout << (commands.remove_student(id) ? "Студент удалён\n" : "Студент не найден\n");
    } else {
        std::string name;
        int room_id = 0;
        if (!read_name(name) || !read_int("ID комнаты: ", room_id)) {
            return;
        }
        bool success =
            choice == 1 ? commands.add_student(id, name, room_id) : commands.update_student(id, name, room_id);
        std::cout << (success ? "Сохранено\n" : "Не удалось сохранить: проверьте ID и комнату\n");
    }
}

void print_menu() {
    std::cout << "\n1. Общежития\n"
              << "2. Комнаты\n"
              << "3. Студенты\n"
              << "4. Найти комнаты по критерию\n"
              << "5. Количество и сумма цен по критерию\n"
              << "6. Самые дорогие комнаты\n"
              << "7. Удалить комнаты по критерию\n"
              << "0. Выход\n";
}

int main() {
    Campus campus;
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
            dormitory_menu(campus);
        } else if (choice == 2) {
            room_menu(campus);
        } else if (choice == 3) {
            student_menu(campus);
        } else if (choice == 4 || choice == 5 || choice == 7) {
            int value = 0;
            const RoomCriterion* criterion = read_criterion(campus, value);
            if (!criterion) {
                continue;
            }
            if (choice == 4) {
                print_rooms(campus.queries().select(*criterion, value));
            } else if (choice == 5) {
                std::cout << "Количество: " << campus.queries().count(*criterion, value) << '\n'
                          << "Сумма цен: " << campus.queries().total_price(*criterion, value) << '\n';
            } else {
                std::cout << "Удалено комнат: " << campus.commands().remove_matching(*criterion, value) << '\n'
                          << "Комнаты с проживающими студентами сохраняются\n";
            }
        } else if (choice == 6) {
            int count = 0;
            if (read_int("Количество комнат: ", count)) {
                if (count < 0) {
                    std::cout << "Ошибка: количество не может быть отрицательным\n";
                } else {
                    print_rooms(campus.queries().top_rooms(static_cast<std::size_t>(count)));
                }
            }
        } else {
            std::cout << "Ошибка: такого пункта меню нет\n";
        }
    }
}
