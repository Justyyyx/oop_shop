#pragma once
#include "Product.hpp"

class Smartphone : public Electronics {
public:
    Smartphone(const std::string& name, const Price& price,
               const Quantity& quantity, const Weight& weight);
    std::unique_ptr<Product> clone() const override;
    void transferTo(Warehouse& other) override;
};

class Laptop : public Electronics {
public:
    Laptop(const std::string& name, const Price& price,
           const Quantity& quantity, const Weight& weight);
    std::unique_ptr<Product> clone() const override;
    void transferTo(Warehouse& other) override;
};

class TShirt : public Clothing {
public:
    TShirt(const std::string& name, const Price& price,
           const Quantity& quantity, const Weight& weight);
    std::unique_ptr<Product> clone() const override;
    void transferTo(Warehouse& other) override;
};

class Jacket : public Clothing {
public:
    Jacket(const std::string& name, const Price& price,
           const Quantity& quantity, const Weight& weight);
    std::unique_ptr<Product> clone() const override;
    void transferTo(Warehouse& other) override;
};

class Milk : public Food {
public:
    Milk(const std::string& name, const Price& price,
         const Quantity& quantity, const Weight& weight);
    std::unique_ptr<Product> clone() const override;
    void transferTo(Warehouse& other) override;
};

class Bread : public Food {
public:
    Bread(const std::string& name, const Price& price,
          const Quantity& quantity, const Weight& weight);
    std::unique_ptr<Product> clone() const override;
    void transferTo(Warehouse& other) override;
};