#include "Selection.h"

#include <limits>
#include <stdexcept>
#include <utility>

Selection::Selection(const Selection& other)
    : data_(other.capacity_ ? std::make_unique<std::weak_ptr<const Station>[]>(other.capacity_) : nullptr),
      size_(other.size_), capacity_(other.capacity_) {
    for (std::size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
    }
}

Selection::Selection(Selection&& other) noexcept
    : data_(std::move(other.data_)), size_(std::exchange(other.size_, 0)),
      capacity_(std::exchange(other.capacity_, 0)) {}

Selection& Selection::operator=(const Selection& other) {
    if (this != &other) {
        Selection copy(other);
        *this = std::move(copy);
    }
    return *this;
}

Selection& Selection::operator=(Selection&& other) noexcept {
    if (this != &other) {
        data_ = std::move(other.data_);
        size_ = std::exchange(other.size_, 0);
        capacity_ = std::exchange(other.capacity_, 0);
    }
    return *this;
}

std::size_t Selection::size() const noexcept {
    return size_;
}

std::size_t Selection::capacity() const noexcept {
    return capacity_;
}

bool Selection::empty() const noexcept {
    return size_ == 0;
}

const std::weak_ptr<const Station>& Selection::operator[](std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Индекс вне границы");
    }
    return data_[index];
}

void Selection::add(const std::weak_ptr<const Station>& station) {
    std::weak_ptr<const Station> element = station;
    if (size_ == capacity_) {
        const std::size_t max = std::numeric_limits<std::size_t>::max() / sizeof(std::weak_ptr<const Station>);
        if (capacity_ > max / 2) {
            throw std::length_error("Превышена вместимость выборки");
        }
        const std::size_t next = capacity_ ? capacity_ * 2 : 1;
        auto data = std::make_unique<std::weak_ptr<const Station>[]>(next);
        for (std::size_t i = 0; i < size_; ++i) {
            data[i] = std::move(data_[i]);
        }
        data_ = std::move(data);
        capacity_ = next;
    }
    data_[size_++] = std::move(element);
}
