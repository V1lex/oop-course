#pragma once

#include "Room.h"

#include <string>

class RoomCriterion {
public:
    virtual ~RoomCriterion() = default;
    virtual std::string name() const = 0;
    virtual bool matches(const Room& room, int value) const = 0;
};

class FloorCriterion : public RoomCriterion {
public:
    std::string name() const override;
    bool matches(const Room& room, int value) const override;
};

class DormitoryCriterion : public RoomCriterion {
public:
    std::string name() const override;
    bool matches(const Room& room, int value) const override;
};
