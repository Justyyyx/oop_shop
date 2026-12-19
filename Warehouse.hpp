#pragma once
#include "Product.hpp"
#include <cstddef>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

class Warehouse {
public:
    using Container = std::vector<std::unique_ptr<Product>>;

    class Iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = Product;
        using difference_type = std::ptrdiff_t;
        using pointer = Product*;
        using reference = Product&;

    private:
        Container::iterator current_;
        Container::iterator end_;

        void skipEmpty() noexcept;

    public:
        Iterator(Container::iterator current, Container::iterator end) noexcept;
        reference operator*() const noexcept;
        pointer operator->() const noexcept;
        Iterator& operator++() noexcept;
        Iterator operator++(int) noexcept;
        bool operator==(const Iterator& other) const noexcept;
        bool operator!=(const Iterator& other) const noexcept;
    };

    class ConstIterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = const Product;
        using difference_type = std::ptrdiff_t;
        using pointer = const Product*;
        using reference = const Product&;

    private:
        Container::const_iterator current_;
        Container::const_iterator end_;

        void skipEmpty() noexcept;

    public:
        ConstIterator(Container::const_iterator current, Container::const_iterator end) noexcept;
        reference operator*() const noexcept;
        pointer operator->() const noexcept;
        ConstIterator& operator++() noexcept;
        ConstIterator operator++(int) noexcept;
        bool operator==(const ConstIterator& other) const noexcept;
        bool operator!=(const ConstIterator& other) const noexcept;
    };

private:
    Container products_;
    size_t maxSize_;

public:
    explicit Warehouse(size_t maxSize);
    ~Warehouse() = default;

    // Глубокое копирование и безопасная семантика перемещения
    Warehouse(const Warehouse& other);
    Warehouse& operator=(const Warehouse& other);
    Warehouse(Warehouse&& other) noexcept = default;
    Warehouse& operator=(Warehouse&& other) noexcept = default;

    void addProduct(std::unique_ptr<Product> product);
    void removeById(int id);
    void removeByIndex(size_t index);

    const Product* findById(int id) const noexcept;
    Product* findById(int id) noexcept;
    std::vector<const Product*> findByCategory(const std::string& category) const;
    std::vector<const Product*> findByPrice(const Price& price) const;

    size_t size() const noexcept;
    size_t maxSize() const noexcept;

    Iterator begin() noexcept;
    Iterator end() noexcept;
    ConstIterator begin() const noexcept;
    ConstIterator end() const noexcept;
};