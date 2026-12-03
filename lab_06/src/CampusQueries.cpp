#include "CampusQueries.h"

#include "Campus.h"

#include <algorithm>

bool compare_rooms(const Room* first, const Room* second) {
    if (first->price() != second->price()) {
        return first->price() > second->price();
    }
    return first->id() < second->id();
}

CampusQueries::CampusQueries(const Campus& campus) : campus_(campus) {}

const Dormitory* CampusQueries::find_dormitory(int id) const {
    auto it = campus_.dormitories_.find(id);
    return it == campus_.dormitories_.end() ? nullptr : &it->second;
}

const Room* CampusQueries::find_room(int id) const {
    auto it = campus_.rooms_.find(id);
    return it == campus_.rooms_.end() ? nullptr : it->second.get();
}

const Student* CampusQueries::find_student(int id) const {
    auto it = campus_.students_.find(id);
    return it == campus_.students_.end() ? nullptr : &it->second;
}

const std::map<int, Dormitory>& CampusQueries::dormitories() const {
    return campus_.dormitories_;
}

const std::map<int, std::unique_ptr<Room>>& CampusQueries::rooms() const {
    return campus_.rooms_;
}

const std::map<int, Student>& CampusQueries::students() const {
    return campus_.students_;
}

std::vector<const Room*> CampusQueries::select(const RoomCriterion& criterion, int value) const {
    std::vector<const Room*> result;
    for (const auto& p : campus_.rooms_) {
        if (criterion.matches(*p.second, value)) {
            result.push_back(p.second.get());
        }
    }
    return result;
}

std::size_t CampusQueries::count(const RoomCriterion& criterion, int value) const {
    std::size_t result = 0;
    for (const auto& p : campus_.rooms_) {
        if (criterion.matches(*p.second, value)) {
            ++result;
        }
    }
    return result;
}

double CampusQueries::total_price(const RoomCriterion& criterion, int value) const {
    double sum = 0;
    for (const auto& p : campus_.rooms_) {
        if (criterion.matches(*p.second, value)) {
            sum += p.second->price();
        }
    }
    return sum;
}

std::vector<const Room*> CampusQueries::top_rooms(std::size_t count) const {
    std::vector<const Room*> rooms;
    for (const auto& p : campus_.rooms_) {
        rooms.push_back(p.second.get());
    }
    std::sort(rooms.begin(), rooms.end(), compare_rooms);
    if (count < rooms.size()) {
        rooms.resize(count);
    }
    return rooms;
}
