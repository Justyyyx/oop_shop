#pragma once

class Price {
private:
    int value_;
public:
    explicit Price(int val);
    int getValue() const noexcept;
    void setValue(int newVal);
    bool operator==(const Price& other) const noexcept;
};

class Quantity {
private:
    int value_;
public:
    explicit Quantity(int val);
    int getValue() const noexcept;
    void setValue(int newVal);
    void change(int delta);
};

class Weight {
private:
    double value_;
public:
    explicit Weight(double val);
    double getValue() const noexcept;
    void setValue(double newVal);
};