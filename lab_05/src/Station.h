#pragma once

#include <cstddef>
#include <ostream>
#include <string>

class Station {
public:
    Station(std::string name, std::string line, std::size_t flow);
    Station(const Station& other);
    Station(Station&& other) noexcept;
    Station& operator=(const Station& other) = default;
    Station& operator=(Station&& other) noexcept = default;
    ~Station();

    const std::string& name() const noexcept;
    const std::string& line() const noexcept;
    std::size_t flow() const noexcept;
    static std::size_t live_count() noexcept;
    bool operator<(const Station& other) const noexcept;
    bool operator==(const Station& other) const noexcept;

private:
    std::string name_;
    std::string line_;
    std::size_t flow_;
    static std::size_t live_count_;
};

std::ostream& operator<<(std::ostream& os, const Station& station);
