#include "ConcreteProducts.hpp"
#include "Warehouse.hpp"

Smartphone::Smartphone(const std::string& name, const Price& price,
                       const Quantity& quantity, const Weight& weight)
    : Electronics(name, price, quantity, weight) {}

std::unique_ptr<Product> Smartphone::clone() const {
    return std::make_unique<Smartphone>(*this);
}

void Smartphone::transferTo(Warehouse& other) {
    other.addProduct(clone());
}

Laptop::Laptop(const std::string& name, const Price& price,
               const Quantity& quantity, const Weight& weight)
    : Electronics(name, price, quantity, weight) {}

std::unique_ptr<Product> Laptop::clone() const {
    return std::make_unique<Laptop>(*this);
}

void Laptop::transferTo(Warehouse& other) {
    other.addProduct(clone());
}

TShirt::TShirt(const std::string& name, const Price& price,
               const Quantity& quantity, const Weight& weight)
    : Clothing(name, price, quantity, weight) {}

std::unique_ptr<Product> TShirt::clone() const {
    return std::make_unique<TShirt>(*this);
}

void TShirt::transferTo(Warehouse& other) {
    other.addProduct(clone());
}

Jacket::Jacket(const std::string& name, const Price& price,
               const Quantity& quantity, const Weight& weight)
    : Clothing(name, price, quantity, weight) {}

std::unique_ptr<Product> Jacket::clone() const {
    return std::make_unique<Jacket>(*this);
}

void Jacket::transferTo(Warehouse& other) {
    other.addProduct(clone());
}

Milk::Milk(const std::string& name, const Price& price,
           const Quantity& quantity, const Weight& weight)
    : Food(name, price, quantity, weight) {}

std::unique_ptr<Product> Milk::clone() const {
    return std::make_unique<Milk>(*this);
}

void Milk::transferTo(Warehouse& other) {
    other.addProduct(clone());
}

Bread::Bread(const std::string& name, const Price& price,
             const Quantity& quantity, const Weight& weight)
    : Food(name, price, quantity, weight) {}

std::unique_ptr<Product> Bread::clone() const {
    return std::make_unique<Bread>(*this);
}

void Bread::transferTo(Warehouse& other) {
    other.addProduct(clone());
}