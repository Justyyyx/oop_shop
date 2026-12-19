#include "Warehouse.hpp"
#include <algorithm>
#include <stdexcept>

void Warehouse::Iterator::skipEmpty() noexcept {
    while (current_ != end_ && !(*current_)) {
        ++current_;
    }
}

Warehouse::Iterator::Iterator(Container::iterator current, Container::iterator end) noexcept
    : current_(current), end_(end) {
    skipEmpty();
}

Warehouse::Iterator::reference Warehouse::Iterator::operator*() const noexcept {
    return **current_;
}

Warehouse::Iterator::pointer Warehouse::Iterator::operator->() const noexcept {
    return current_->get();
}

Warehouse::Iterator& Warehouse::Iterator::operator++() noexcept {
    ++current_;
    skipEmpty();
    return *this;
}

Warehouse::Iterator Warehouse::Iterator::operator++(int) noexcept {
    Iterator tmp = *this;
    ++(*this);
    return tmp;
}

bool Warehouse::Iterator::operator==(const Iterator& other) const noexcept {
    return current_ == other.current_;
}

bool Warehouse::Iterator::operator!=(const Iterator& other) const noexcept {
    return current_ != other.current_;
}

void Warehouse::ConstIterator::skipEmpty() noexcept {
    while (current_ != end_ && !(*current_)) {
        ++current_;
    }
}

Warehouse::ConstIterator::ConstIterator(Container::const_iterator current,
                                      Container::const_iterator end) noexcept
    : current_(current), end_(end) {
    skipEmpty();
}

Warehouse::ConstIterator::reference Warehouse::ConstIterator::operator*() const noexcept {
    return **current_;
}

Warehouse::ConstIterator::pointer Warehouse::ConstIterator::operator->() const noexcept {
    return current_->get();
}

Warehouse::ConstIterator& Warehouse::ConstIterator::operator++() noexcept {
    ++current_;
    skipEmpty();
    return *this;
}

Warehouse::ConstIterator Warehouse::ConstIterator::operator++(int) noexcept {
    ConstIterator tmp = *this;
    ++(*this);
    return tmp;
}

bool Warehouse::ConstIterator::operator==(const ConstIterator& other) const noexcept {
    return current_ == other.current_;
}

bool Warehouse::ConstIterator::operator!=(const ConstIterator& other) const noexcept {
    return current_ != other.current_;
}

Warehouse::Warehouse(size_t maxSize) : maxSize_(maxSize) {
    if (maxSize_ == 0) {
        throw std::invalid_argument("Warehouse maxSize must be greater than 0");
    }
    products_.reserve(maxSize_);
}

Warehouse::Warehouse(const Warehouse& other) : maxSize_(other.maxSize_) {
    products_.reserve(other.products_.size());
    for (const auto& item : other.products_) {
        if (item) {
            products_.push_back(item->clone());
        }
    }
}

Warehouse& Warehouse::operator=(const Warehouse& other) {
    if (this == &other) {
        return *this;
    }
    Container copy;
    copy.reserve(other.products_.size());
    for (const auto& item : other.products_) {
        if (item) {
            copy.push_back(item->clone());
        }
    }
    products_ = std::move(copy);
    maxSize_ = other.maxSize_;
    return *this;
}

void Warehouse::addProduct(std::unique_ptr<Product> product) {
    if (!product) {
        throw std::invalid_argument("Cannot add null product");
    }
    if (products_.size() >= maxSize_) {
        throw std::overflow_error("Warehouse capacity limit reached");
    }
    products_.push_back(std::move(product));
}

void Warehouse::removeById(int id) {
    auto it = std::find_if(products_.begin(), products_.end(),
                           [id](const std::unique_ptr<Product>& p) {
                               return p && p->getId() == id;
                           });
    if (it == products_.end()) {
        throw std::out_of_range("Product with given ID not found");
    }
    products_.erase(it);
}

void Warehouse::removeByIndex(size_t index) {
    if (index >= products_.size()) {
        throw std::out_of_range("Index out of range");
    }
    products_.erase(products_.begin() + static_cast<Container::difference_type>(index));
}

const Product* Warehouse::findById(int id) const noexcept {
    for (const auto& p : products_) {
        if (p && p->getId() == id) {
            return p.get();
        }
    }
    return nullptr;
}

Product* Warehouse::findById(int id) noexcept {
    return const_cast<Product*>(static_cast<const Warehouse*>(this)->findById(id));
}

std::vector<const Product*> Warehouse::findByCategory(const std::string& category) const {
    std::vector<const Product*> result;
    for (const auto& p : products_) {
        if (p && p->getCategory() == category) {
            result.push_back(p.get());
        }
    }
    return result;
}

std::vector<const Product*> Warehouse::findByPrice(const Price& price) const {
    std::vector<const Product*> result;
    for (const auto& p : products_) {
        if (p && p->getPrice() == price) {
            result.push_back(p.get());
        }
    }
    return result;
}

size_t Warehouse::size() const noexcept {
    return products_.size();
}

size_t Warehouse::maxSize() const noexcept {
    return maxSize_;
}

Warehouse::Iterator Warehouse::begin() noexcept {
    return Iterator(products_.begin(), products_.end());
}

Warehouse::Iterator Warehouse::end() noexcept {
    return Iterator(products_.end(), products_.end());
}

Warehouse::ConstIterator Warehouse::begin() const noexcept {
    return ConstIterator(products_.begin(), products_.end());
}

Warehouse::ConstIterator Warehouse::end() const noexcept {
    return ConstIterator(products_.end(), products_.end());
}