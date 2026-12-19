#pragma once
#include "Attributes.hpp"
#include <memory>
#include <string>

class Warehouse;

class Product {
private:
    static int nextId_;
    int id_;
    std::string name_;
    Price price_;
    Quantity quantity_;
    Weight weight_;
    std::string category_;

protected:
    Product(int id, const std::string& name, const Price& price,
            const Quantity& quantity, const Weight& weight,
            const std::string& category);

public:
    Product(const std::string& name, const Price& price,
            const Quantity& quantity, const Weight& weight,
            const std::string& category);
    virtual ~Product() = default;

    Product(const Product&) = default;
    Product& operator=(const Product&) = default;
    Product(Product&&) noexcept = default;
    Product& operator=(Product&&) noexcept = default;

    virtual std::unique_ptr<Product> clone() const = 0;
    virtual void transferTo(Warehouse& other);

    int getId() const noexcept;
    const std::string& getName() const noexcept;
    const Price& getPrice() const noexcept;
    const Quantity& getQuantity() const noexcept;
    const Weight& getWeight() const noexcept;
    const std::string& getCategory() const noexcept;

    void setPrice(const Price& newPrice);
    void changeQuantity(int delta);
};

class Electronics : public Product {
protected:
    Electronics(int id, const std::string& name, const Price& price,
                const Quantity& quantity, const Weight& weight);
public:
    Electronics(const std::string& name, const Price& price,
                const Quantity& quantity, const Weight& weight);
};

class Clothing : public Product {
protected:
    Clothing(int id, const std::string& name, const Price& price,
             const Quantity& quantity, const Weight& weight);
public:
    Clothing(const std::string& name, const Price& price,
             const Quantity& quantity, const Weight& weight);
};

class Food : public Product {
protected:
    Food(int id, const std::string& name, const Price& price,
         const Quantity& quantity, const Weight& weight);
public:
    Food(const std::string& name, const Price& price,
         const Quantity& quantity, const Weight& weight);
};