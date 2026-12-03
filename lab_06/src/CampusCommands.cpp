#include "CampusCommands.h"

#include "Campus.h"

#include <vector>

CampusCommands::CampusCommands(Campus& campus) : campus_(campus) {}

bool CampusCommands::add_dormitory(int id, const std::string& name, int base_price) {
    if (id <= 0 || name.empty() || base_price < 0 || campus_.dormitories_.count(id)) {
        return false;
    }
    campus_.dormitories_.emplace(id, Dormitory{id, name, base_price});
    return true;
}

bool CampusCommands::update_dormitory(int id, const std::string& name, int base_price) {
    auto it = campus_.dormitories_.find(id);
    if (it == campus_.dormitories_.end() || name.empty() || base_price < 0) {
        return false;
    }
    it->second.name = name;
    it->second.base_price = base_price;
    return true;
}

bool CampusCommands::remove_dormitory(int id) {
    for (const auto& p : campus_.rooms_) {
        if (p.second->dormitory() == id) {
            return false;
        }
    }
    return campus_.dormitories_.erase(id) != 0;
}

bool CampusCommands::valid_room(const std::string& type, int id, int dormitory, int floor, int number) const {
    if (id <= 0 || floor <= 0 || number <= 0 || !campus_.dormitories_.count(dormitory) || !campus_.room_types_.count(type)) {
        return false;
    }
    for (const auto& p : campus_.rooms_) {
        if (p.first != id && p.second->dormitory() == dormitory && p.second->number() == number) {
            return false;
        }
    }
    return true;
}

bool CampusCommands::add_room(const std::string& type, int id, int dormitory, int floor, int number) {
    if (campus_.rooms_.count(id) || !valid_room(type, id, dormitory, floor, number)) {
        return false;
    }
    auto factory = campus_.room_types_.at(type);

    auto room = factory(id, campus_.dormitories_.at(dormitory), floor, number);

    campus_.rooms_[id] = std::move(room);
    return true;
}

bool CampusCommands::update_room(const std::string& type, int id, int dormitory, int floor, int number) {
    if (!campus_.rooms_.count(id) || !valid_room(type, id, dormitory, floor, number)) {
        return false;
    }
    auto factory = campus_.room_types_.at(type);

    auto room = factory(id, campus_.dormitories_.at(dormitory), floor, number);

    campus_.rooms_[id] = std::move(room);
    return true;
}

bool CampusCommands::remove_room(int id) {
    for (const auto& p : campus_.students_) {
        if (p.second.room_id == id) {
            return false;
        }
    }
    return campus_.rooms_.erase(id) != 0;
}

bool CampusCommands::add_student(int id, const std::string& name, int room_id) {
    if (id <= 0 || name.empty() || !campus_.rooms_.count(room_id) || campus_.students_.count(id)) {
        return false;
    }
    campus_.students_.emplace(id, Student{id, name, room_id});
    return true;
}

bool CampusCommands::update_student(int id, const std::string& name, int room_id) {
    auto it = campus_.students_.find(id);
    if (it == campus_.students_.end() || name.empty() || !campus_.rooms_.count(room_id)) {
        return false;
    }
    it->second.name = name;
    it->second.room_id = room_id;
    return true;
}

bool CampusCommands::remove_student(int id) {
    return campus_.students_.erase(id) != 0;
}

std::size_t CampusCommands::remove_matching(const RoomCriterion& criterion, int value) {
    std::vector<int> ids;
    for (const auto& p : campus_.rooms_) {
        if (criterion.matches(*p.second, value)) {
            ids.push_back(p.first);
        }
    }
    std::size_t removed = 0;
    for (int id : ids) {
        if (remove_room(id)) {
            ++removed;
        }
    }
    return removed;
}
