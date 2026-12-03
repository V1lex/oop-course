#pragma once

#include "Dormitory.h"

#include <string>

class Room {
public:
    Room(int id, const Dormitory& dormitory, int floor, int number);
    virtual ~Room() = default;

    int id() const;
    int dormitory() const;
    int floor() const;
    int number() const;
    int base_price() const;
    virtual std::string type() const = 0;
    virtual long long price() const = 0;

private:
    int id_;
    const Dormitory& dormitory_;
    int floor_;
    int number_;
};

class StandardRoom : public Room {
public:
    StandardRoom(int id, const Dormitory& dormitory, int floor, int number);
    std::string type() const override;
    long long price() const override;
};

class ImprovedRoom : public Room {
public:
    ImprovedRoom(int id, const Dormitory& dormitory, int floor, int number);
    std::string type() const override;
    long long price() const override;
};

class LuxuryRoom : public Room {
public:
    LuxuryRoom(int id, const Dormitory& dormitory, int floor, int number);
    std::string type() const override;
    long long price() const override;
};
