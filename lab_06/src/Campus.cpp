#include "Campus.h"

#include <utility>

std::unique_ptr<Room> create_standard(int id, const Dormitory& dormitory, int floor, int number) {
    return std::make_unique<StandardRoom>(id, dormitory, floor, number);
}

std::unique_ptr<Room> create_improved(int id, const Dormitory& dormitory, int floor, int number) {
    return std::make_unique<ImprovedRoom>(id, dormitory, floor, number);
}

std::unique_ptr<Room> create_luxury(int id, const Dormitory& dormitory, int floor, int number) {
    return std::make_unique<LuxuryRoom>(id, dormitory, floor, number);
}

Campus::Campus() {
    register_room_type("Стандартная", create_standard);
    register_room_type("Улучшенная", create_improved);
    register_room_type("Люкс", create_luxury);
    register_criterion(std::make_unique<FloorCriterion>());
    register_criterion(std::make_unique<DormitoryCriterion>());
}

CampusCommands Campus::commands() {
    return CampusCommands(*this);
}

CampusQueries Campus::queries() const {
    return CampusQueries(*this);
}

void Campus::register_room_type(const std::string& name, RoomFactory factory) {
    if (factory) {
        room_types_[name] = factory;
    }
}

void Campus::register_criterion(std::unique_ptr<RoomCriterion> criterion) {
    if (criterion) {
        criteria_.push_back(std::move(criterion));
    }
}

const std::map<std::string, Campus::RoomFactory>& Campus::room_types() const {
    return room_types_;
}

const std::vector<std::unique_ptr<RoomCriterion>>& Campus::criteria() const {
    return criteria_;
}
