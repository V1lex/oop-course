#pragma once

#include "Station.h"

#include <string>
#include <utility>

class Selector {
public:
    virtual ~Selector() = default;

    virtual bool matches(const Station& station) const = 0;
};

class LineSelector : public Selector {
public:
    LineSelector(std::string line) : line_(std::move(line)) {}

    bool matches(const Station& station) const override {
        return station.line() == line_;
    }

private:
    std::string line_;
};

class AllSelector : public Selector {
public:
    bool matches(const Station&) const override {
        return true;
    }
};
