#include "Product.hpp"
#include "Warehouse.hpp"
#include <stdexcept>

int Product::nextId_ = 1;

Product::Product(int id, const std::string& name, const Price& price,
                 const Quantity& quantity, const Weight& weight,
                 const std::string& category)
    : id_(id), name_(name), price_(price), quantity_(quantity),
      weight_(weight), category_(category) {
    if (name_.empty()) {
        throw std::invalid_argument("Product name cannot be empty");
    }
}

Product::Product(const std::string& name, const Price& price,
                 const Quantity& quantity, const Weight& weight,
                 const std::string& category)
    : Product(nextId_++, name, price, quantity, weight, category) {}

int Product::getId() const noexcept { return id_; }
const std::string& Product::getName() const noexcept { return name_; }
const Price& Product::getPrice() const noexcept { return price_; }
const Quantity& Product::getQuantity() const noexcept { return quantity_; }
const Weight& Product::getWeight() const noexcept { return weight_; }
const std::string& Product::getCategory() const noexcept { return category_; }

void Product::setPrice(const Price& newPrice) {
    price_ = newPrice;
}

void Product::changeQuantity(int delta) {
    quantity_.change(delta);
}

void Product::transferTo(Warehouse& other) {
    other.addProduct(this->clone());
}

Electronics::Electronics(int id, const std::string& name, const Price& price,
                       const Quantity& quantity, const Weight& weight)
    : Product(id, name, price, quantity, weight, "electronics") {}

Electronics::Electronics(const std::string& name, const Price& price,
                       const Quantity& quantity, const Weight& weight)
    : Product(name, price, quantity, weight, "electronics") {}

Clothing::Clothing(int id, const std::string& name, const Price& price,
                   const Quantity& quantity, const Weight& weight)
    : Product(id, name, price, quantity, weight, "clothing") {}

Clothing::Clothing(const std::string& name, const Price& price,
                   const Quantity& quantity, const Weight& weight)
    : Product(name, price, quantity, weight, "clothing") {}

Food::Food(int id, const std::string& name, const Price& price,
           const Quantity& quantity, const Weight& weight)
    : Product(id, name, price, quantity, weight, "food") {}

Food::Food(const std::string& name, const Price& price,
           const Quantity& quantity, const Weight& weight)
    : Product(name, price, quantity, weight, "food") {}