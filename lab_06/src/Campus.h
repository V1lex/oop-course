#pragma once

#include "CampusCommands.h"
#include "CampusQueries.h"
#include "Dormitory.h"
#include "Room.h"
#include "RoomCriterion.h"
#include "Student.h"

#include <map>
#include <memory>
#include <string>
#include <vector>

class Campus {
public:
    using RoomFactory = std::unique_ptr<Room> (*)(int, const Dormitory&, int, int);

    Campus();
    CampusCommands commands();
    CampusQueries queries() const;
    void register_room_type(const std::string& name, RoomFactory factory);
    void register_criterion(std::unique_ptr<RoomCriterion> criterion);
    const std::map<std::string, RoomFactory>& room_types() const;
    const std::vector<std::unique_ptr<RoomCriterion>>& criteria() const;

private:
    friend class CampusCommands;
    friend class CampusQueries;
    std::map<int, Dormitory> dormitories_;
    std::map<int, std::unique_ptr<Room>> rooms_;
    std::map<int, Student> students_;
    std::map<std::string, RoomFactory> room_types_;
    std::vector<std::unique_ptr<RoomCriterion>> criteria_;
};
