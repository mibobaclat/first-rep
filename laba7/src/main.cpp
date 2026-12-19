#include "Database.h"
#include "Models.h"

#include <cassert>
#include <cstdio>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace sqlite_orm;

int createCategory(Storage& storage, const std::string& name) {
    Category category{0, name};
    return storage.insert(category);
}

int createProduct(Storage& storage, const std::string& name, double price, int categoryId) {
    Product product{0, name, price, categoryId};
    return storage.insert(product);
}

std::vector<Product> getProductsByCategory(Storage& storage, int categoryId) {
    return storage.get_all<Product>(where(c(&Product::categoryId) == categoryId));
}

void updateProductCategory(Storage& storage, int productId, int newCategoryId) {
    Product product = storage.get<Product>(productId);
    product.categoryId = newCategoryId;
    storage.update(product);
}

void deleteCategory(Storage& storage, int categoryId) {
    storage.remove<Category>(categoryId);
}

void printAll(Storage& storage) {
    for (const auto& category : storage.get_all<Category>()) {
        std::cout << category.name << " (id = " << category.id << "):\n";
        auto products = getProductsByCategory(storage, category.id);
        if (products.empty()) {
            std::cout << "    no products\n";
        }
        for (const auto& product : products) {
            std::cout << "    " << product.id << ". " << product.name
                      << " - " << product.price << "\n";
        }
    }
    std::cout << "Total products: " << storage.count<Product>() << "\n\n";
}

int main() {
    std::remove("shop.db");
    auto storage = initStorage("shop.db");
    storage.sync_schema();
    storage.pragma.foreign_keys(true);

    std::cout << std::fixed << std::setprecision(2);

    int ph = createCategory(storage, "Phones");
    int lap = createCategory(storage, "Laptops");

    createProduct(storage, "Samsung Galaxy A55", 420.00, ph);
    createProduct(storage, "Xiaomi Redmi Note 13", 250.00, ph);
    int macbook = createProduct(storage, "MacBook Air M2", 1100.00, ph);
    createProduct(storage, "Lenovo IdeaPad 3", 650.00, lap);

    assert(getProductsByCategory(storage, ph).size() == 3);
    assert(getProductsByCategory(storage, lap).size() == 1);

    std::cout << "--- Create ---\n";
    printAll(storage);

    updateProductCategory(storage, macbook, lap);
    assert(getProductsByCategory(storage, ph).size() == 2);
    assert(getProductsByCategory(storage, lap).size() == 2);

    std::cout << "--- Update: MacBook moved to Laptops ---\n";
    printAll(storage);

    deleteCategory(storage, ph);
    assert(getProductsByCategory(storage, ph).empty());
    assert(storage.count<Product>() == 2);

    std::cout << "--- Delete: category Phones ---\n";
    printAll(storage);

    return 0;
}
