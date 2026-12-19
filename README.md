# Отчёт / README: Система управления складом и каталогом товаров (`Warehouse`)

## 1. Язык и окружение
* **Язык реализации:** C++17 (`std::unique_ptr`, `std::vector`, пользовательские итераторы, совместимые с `range-based for`).
* **Организация кода:** разбиение на заголовочные файлы (`.hpp`) и файлы реализации (`.cpp`) с директивой `#pragma once`:
  * `Attributes.hpp` / `Attributes.cpp` — классы-обёртки атрибутов (`Price`, `Quantity`, `Weight`);
  * `Product.hpp` / `Product.cpp` — базовый класс `Product` и промежуточные категории (`Electronics`, `Clothing`, `Food`);
  * `ConcreteProducts.hpp` / `ConcreteProducts.cpp` — конкретные товары (`Smartphone`, `Laptop`, `TShirt`, `Jacket`, `Milk`, `Bread`);
  * `ProductFactory.hpp` / `ProductFactory.cpp` — фабрика и конкретные создатели товаров;
  * `Warehouse.hpp` / `Warehouse.cpp` — контейнер склада и итераторы (`Iterator`, `ConstIterator`);
  * `main.cpp` — демонстрационные сценарии.

---

## 2. Единицы измерения и инварианты атрибутов
* **`Price` (`int`)** — цена единицы товара в условных денежных единицах (целое число, в сценариях: `799`, `749`, `779`, `25`, `3`). Инвариант: значение не может быть отрицательным (`< 0` выбрасывает `std::invalid_argument`).
* **`Quantity` (`int`)** — остаток на складе в штуках (`шт.`). Инвариант: значение и итоговый остаток после `change(delta)` не могут быть отрицательными.
* **`Weight` (`double`)** — вес единицы товара в килограммах (`кг`, например `0.17`, `0.2`, `1.05`). Инвариант: значение не может быть отрицательным (`< 0.0`).
* **`id` (`int`)** — уникальный идентификатор товара, генерируемый статическим счётчиком `Product::nextId_` (начиная с `1`).
* **`category` (`std::string`)** — строковый идентификатор категории (`"electronics"`, `"clothing"`, `"food"`).

---

## 3. Роли паттернов проектирования
* **Фабричный метод (`ProductFactory` → `SmartphoneFactory`, `LaptopFactory`, `TShirtFactory`, `JacketFactory`, `MilkFactory`, `BreadFactory`):** инкапсулирует создание объектов-атрибутов и конкретных товаров, возвращая владение через `std::unique_ptr<Product>`.
* **Прототип / клонирование (`Product::clone()`):** обеспечивает глубокое полиморфное копирование товаров при копировании склада и при переносе через `transferTo(Warehouse&)`, предотвращая срезку типов (object slicing) и двойное владение.
* **Итератор (`Warehouse::Iterator`, `Warehouse::ConstIterator`):** скрывает внутренний контейнер `std::vector<std::unique_ptr<Product>>`, пропускает пустые слоты и даёт доступ к `Product&` / `const Product&` в циклах `range-based for`.
* **RAII и управление владением (`Warehouse`):** контейнер владеет товарами через `std::vector<std::unique_ptr<Product>>`, реализует глубокое копирование (конструктор копирования и оператор `=`) и безопасную семантику перемещения (`noexcept`).

---

## 4. Согласованный API

### Классы атрибутов
* `Price(int val)` — `getValue() const noexcept`, `setValue(int newVal)`, `operator==`.
* `Quantity(int val)` — `getValue() const noexcept`, `setValue(int newVal)`, `change(int delta)`.
* `Weight(double val)` — `getValue() const noexcept`, `setValue(double newVal)`.

### Товар (`Product`)
* Чтение: `getId()`, `getName()`, `getPrice()`, `getQuantity()`, `getWeight()`, `getCategory()`.
* Изменение и действия: `setPrice(const Price&)`, `changeQuantity(int delta)`, `transferTo(Warehouse& other)`, `clone() const`.

### Фабрика (`ProductFactory`)
* `createProduct(const std::string& name, int price, int quantity, double weight) const -> std::unique_ptr<Product>`.

### Склад (`Warehouse`)
* Конструкторы/присваивание: `Warehouse(size_t maxSize)`, копирование (глубокое), перемещение (`noexcept`).
* Управление составом: `addProduct(std::unique_ptr<Product>)`, `removeById(int id)`, `removeByIndex(size_t index)`, `size()`, `maxSize()`.
* Поиск: `findById(int id)` (константная и неконстантная версии), `findByCategory(const std::string&)`, `findByPrice(const Price&)`.
* Итерация: `begin()`, `end()`, `begin() const`, `end() const`.

---

## 5. Команды сборки и запуска

### Сборка (C++17)
```bash
g++ -std=c++17 -Wall -Wextra Attributes.cpp Product.cpp ConcreteProducts.cpp ProductFactory.cpp Warehouse.cpp main.cpp -o warehouse_app.exe
```

### Запуск
```bash
./warehouse_app.exe
```
*(В PowerShell при необходимости: `.\warehouse_app.exe`.)*

---

## 6. Результаты демонстрационных сценариев

| Сценарий | Что проверялось | Фактический результат |
| :--- | :--- | :--- |
| **Сценарий 1** | Создание `mainWh` (10), добавление товаров через фабрики, обход итератором | `3/10`: ID 1 `Galaxy S25` (`electronics`, `799`, `15`, `0.17`), ID 2 `Basic Tee` (`clothing`, `25`, `50`, `0.2`), ID 3 `Farm Milk` (`food`, `3`, `40`, `1.05`) |
| **Сценарий 2** | Глубокое копирование в `backupWh` и изменение ID 1 (`749`, `10`) | Оригинал не изменился (`799`, `15`), в копии `Galaxy S25` имеет `749` и `10` |
| **Сценарий 3** | Перемещение `backupWh` в `movedWh` (`std::move`) | `movedWh` (`3/10`) содержит товары с изменёнными значениями (`749`, `10`) |
| **Сценарий 4** | Поиск по категории/цене, удаление по индексу (`1`) и ID (`3`) | Найдено по `1` товару в `electronics` и по цене `25`; в `mainWh` остался `1/10` (`Galaxy S25`) |
| **Сценарий 5** | Изменение остатка (`-2` → `13`) и цены (`779`), перенос в `branchWh` (5) | В `branchWh` (`1/5`): ID 1 `Galaxy S25` (`electronics`, `779`, `13`, `0.17`) |

> Примечание по выводу: в `main.cpp` используется сокращение `cat:` для поля `category`. При необходимости его можно заменить на `category:` или `категория:`.