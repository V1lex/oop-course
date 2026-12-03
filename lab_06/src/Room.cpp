#include "Room.h"

Room::Room(int id, const Dormitory& dormitory, int floor, int number)
    : id_(id), dormitory_(dormitory), floor_(floor), number_(number) {}

int Room::id() const {
    return id_;
}

int Room::dormitory() const {
    return dormitory_.id;
}

int Room::floor() const {
    return floor_;
}

int Room::number() const {
    return number_;
}

int Room::base_price() const {
    return dormitory_.base_price;
}

StandardRoom::StandardRoom(int id, const Dormitory& dormitory, int floor, int number)
    : Room(id, dormitory, floor, number) {}

std::string StandardRoom::type() const {
    return "Стандартная";
}

long long StandardRoom::price() const {
    return base_price();
}

ImprovedRoom::ImprovedRoom(int id, const Dormitory& dormitory, int floor, int number)
    : Room(id, dormitory, floor, number) {}

std::string ImprovedRoom::type() const {
    return "Улучшенная";
}

long long ImprovedRoom::price() const {
    return static_cast<long long>(base_price()) * 2;
}

LuxuryRoom::LuxuryRoom(int id, const Dormitory& dormitory, int floor, int number)
    : Room(id, dormitory, floor, number) {}

std::string LuxuryRoom::type() const {
    return "Люкс";
}

long long LuxuryRoom::price() const {
    return static_cast<long long>(base_price()) * 3;
}
