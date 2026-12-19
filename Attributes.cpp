#include "Attributes.hpp"
#include <stdexcept>

Price::Price(int val) {
    setValue(val);
}

int Price::getValue() const noexcept {
    return value_;
}

void Price::setValue(int newVal) {
    if (newVal < 0) {
        throw std::invalid_argument("Price cannot be negative");
    }
    value_ = newVal;
}

bool Price::operator==(const Price& other) const noexcept {
    return value_ == other.value_;
}

Quantity::Quantity(int val) {
    setValue(val);
}

int Quantity::getValue() const noexcept {
    return value_;
}

void Quantity::setValue(int newVal) {
    if (newVal < 0) {
        throw std::invalid_argument("Quantity cannot be negative");
    }
    value_ = newVal;
}

void Quantity::change(int delta) {
    long long updated = static_cast<long long>(value_) + delta;
    if (updated < 0) {
        throw std::invalid_argument("Resulting quantity cannot be negative");
    }
    value_ = static_cast<int>(updated);
}

Weight::Weight(double val) {
    setValue(val);
}

double Weight::getValue() const noexcept {
    return value_;
}

void Weight::setValue(double newVal) {
    if (newVal < 0.0) {
        throw std::invalid_argument("Weight cannot be negative");
    }
    value_ = newVal;
}