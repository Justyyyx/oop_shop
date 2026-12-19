#include "ProductFactory.hpp"

std::unique_ptr<Product> SmartphoneFactory::createProduct(
    const std::string& name, int price, int quantity, double weight) const {
    return std::make_unique<Smartphone>(name, Price(price), Quantity(quantity), Weight(weight));
}

std::unique_ptr<Product> LaptopFactory::createProduct(
    const std::string& name, int price, int quantity, double weight) const {
    return std::make_unique<Laptop>(name, Price(price), Quantity(quantity), Weight(weight));
}

std::unique_ptr<Product> TShirtFactory::createProduct(
    const std::string& name, int price, int quantity, double weight) const {
    return std::make_unique<TShirt>(name, Price(price), Quantity(quantity), Weight(weight));
}

std::unique_ptr<Product> JacketFactory::createProduct(
    const std::string& name, int price, int quantity, double weight) const {
    return std::make_unique<Jacket>(name, Price(price), Quantity(quantity), Weight(weight));
}

std::unique_ptr<Product> MilkFactory::createProduct(
    const std::string& name, int price, int quantity, double weight) const {
    return std::make_unique<Milk>(name, Price(price), Quantity(quantity), Weight(weight));
}

std::unique_ptr<Product> BreadFactory::createProduct(
    const std::string& name, int price, int quantity, double weight) const {
    return std::make_unique<Bread>(name, Price(price), Quantity(quantity), Weight(weight));
}