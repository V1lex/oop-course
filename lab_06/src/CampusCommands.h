#pragma once

#include "RoomCriterion.h"

#include <cstddef>
#include <string>

class Campus;

class CampusCommands {
public:
    CampusCommands(Campus& campus);
    bool add_dormitory(int id, const std::string& name, int base_price);
    bool update_dormitory(int id, const std::string& name, int base_price);
    bool remove_dormitory(int id);
    bool add_room(const std::string& type, int id, int dormitory, int floor, int number);
    bool update_room(const std::string& type, int id, int dormitory, int floor, int number);
    bool remove_room(int id);
    bool add_student(int id, const std::string& name, int room_id);
    bool update_student(int id, const std::string& name, int room_id);
    bool remove_student(int id);
    std::size_t remove_matching(const RoomCriterion& criterion, int value);

private:
    Campus& campus_;
    bool valid_room(const std::string& type, int id, int dormitory, int floor, int number) const;
};
