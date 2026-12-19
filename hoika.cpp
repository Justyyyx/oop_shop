#include "ProductFactory.hpp"
#include "Warehouse.hpp"
#include <iostream>

namespace {
void printWarehouse(const Warehouse& wh, const std::string& title) {
    std::cout << "=== " << title << " (" << wh.size() << "/" << wh.maxSize() << ") ===\n";
    for (const auto& item : wh) {
        std::cout << "  [ID " << item.getId() << "] " << item.getName()
                  << " | cat: " << item.getCategory()
                  << " | price: " << item.getPrice().getValue()
                  << " | qty: " << item.getQuantity().getValue()
                  << " | weight: " << item.getWeight().getValue() << "\n";
    }
}
} // namespace

int main() {
    try {
        // Сценарий 1: Создание склада, добавление через фабрики, итерация
        Warehouse mainWh(10);
        SmartphoneFactory phoneFactory;
        TShirtFactory shirtFactory;
        MilkFactory milkFactory;

        mainWh.addProduct(phoneFactory.createProduct("Galaxy S25", 799, 15, 0.17));
        mainWh.addProduct(shirtFactory.createProduct("Basic Tee", 25, 50, 0.20));
        mainWh.addProduct(milkFactory.createProduct("Farm Milk", 3, 40, 1.05));

        printWarehouse(mainWh, "Scenario 1: Initial Warehouse");

        // Сценарий 2: Глубокое копирование и проверка независимости
        Warehouse backupWh(mainWh);
        if (Product* copiedPhone = backupWh.findById(1)) {
            copiedPhone->setPrice(Price(749));
            copiedPhone->changeQuantity(-5);
        }
        printWarehouse(mainWh, "Scenario 2: Original After Copy Edit");
        printWarehouse(backupWh, "Scenario 2: Modified Copy");

        // Сценарий 3: Семантика перемещения
        Warehouse movedWh(std::move(backupWh));
        printWarehouse(movedWh, "Scenario 3: Moved Warehouse");

        // Сценарий 4: Поиск по категории/цене и удаление по ID / индексу
        auto electronics = mainWh.findByCategory("electronics");
        std::cout << "Scenario 4: Electronics count = " << electronics.size() << "\n";
        auto price25 = mainWh.findByPrice(Price(25));
        std::cout << "Scenario 4: Items priced at 25 = " << price25.size() << "\n";
        mainWh.removeByIndex(1); // удаляем футболку
        mainWh.removeById(3);    // удаляем молоко
        printWarehouse(mainWh, "Scenario 4: After Removals");

        // Сценарий 5: Перемещение между складами через transferTo, изменение цены и остатка
        Warehouse branchWh(5);
        if (Product* phone = mainWh.findById(1)) {
            phone->changeQuantity(-2);
            phone->setPrice(Price(779));
            phone->transferTo(branchWh);
        }
        printWarehouse(branchWh, "Scenario 5: Branch Warehouse After Transfer");
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }
    return 0;
}