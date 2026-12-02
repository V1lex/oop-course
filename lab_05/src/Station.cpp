#include "Station.h"

#include <utility>

std::size_t Station::live_count_ = 0;

Station::Station(std::string name, std::string line, std::size_t flow)
    : name_(std::move(name)), line_(std::move(line)), flow_(flow) {
    ++live_count_;
}

Station::Station(const Station& other)
    : name_(other.name_), line_(other.line_), flow_(other.flow_) {
    ++live_count_;
}

Station::Station(Station&& other) noexcept
    : name_(std::move(other.name_)), line_(std::move(other.line_)), flow_(other.flow_) {
    ++live_count_;
}

Station::~Station() {
    --live_count_;
}

const std::string& Station::name() const noexcept {
    return name_;
}

const std::string& Station::line() const noexcept {
    return line_;
}

std::size_t Station::flow() const noexcept {
    return flow_;
}

std::size_t Station::live_count() noexcept {
    return live_count_;
}

bool Station::operator<(const Station& other) const noexcept {
    return flow_ < other.flow_;
}

bool Station::operator==(const Station& other) const noexcept {
    return flow_ == other.flow_;
}

std::ostream& operator<<(std::ostream& os, const Station& station) {
    return os << station.name() << ' ' << station.line() << ' ' << station.flow();
}
