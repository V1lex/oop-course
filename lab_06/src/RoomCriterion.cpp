#include "RoomCriterion.h"

std::string FloorCriterion::name() const {
    return "Этаж";
}

bool FloorCriterion::matches(const Room& room, int value) const {
    return room.floor() == value;
}

std::string DormitoryCriterion::name() const {
    return "Общежитие (ID)";
}

bool DormitoryCriterion::matches(const Room& room, int value) const {
    return room.dormitory() == value;
}
