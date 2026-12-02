#pragma once

#include "Station.h"

#include <cstddef>
#include <memory>

class Selection {
public:
    Selection() noexcept = default;
    Selection(const Selection& other);
    Selection(Selection&& other) noexcept;
    Selection& operator=(const Selection& other);
    Selection& operator=(Selection&& other) noexcept;
    ~Selection() = default;

    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;
    bool empty() const noexcept;

    const std::weak_ptr<const Station>& operator[](std::size_t index) const;
    void add(const std::weak_ptr<const Station>& station);

private:
    std::unique_ptr<std::weak_ptr<const Station>[]> data_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
};
