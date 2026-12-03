#pragma once

#include "Dormitory.h"
#include "RoomCriterion.h"
#include "Student.h"

#include <cstddef>
#include <map>
#include <memory>
#include <vector>

class Campus;

class CampusQueries {
public:
    CampusQueries(const Campus& campus);
    const Dormitory* find_dormitory(int id) const;
    const Room* find_room(int id) const;
    const Student* find_student(int id) const;
    const std::map<int, Dormitory>& dormitories() const;
    const std::map<int, std::unique_ptr<Room>>& rooms() const;
    const std::map<int, Student>& students() const;
    std::vector<const Room*> select(const RoomCriterion& criterion, int value) const;
    std::size_t count(const RoomCriterion& criterion, int value) const;
    double total_price(const RoomCriterion& criterion, int value) const;
    std::vector<const Room*> top_rooms(std::size_t count) const;

private:
    const Campus& campus_;
};
