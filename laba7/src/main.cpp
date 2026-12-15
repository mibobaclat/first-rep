#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

struct Category {
    int id;
    std::string name;
};

struct Product {
    int id;
    std::string name;
    double price;
    int category_id;
};

class StoreOrm {
    std::vector<Category> categories_;
    std::vector<Product> products_;
    int next_cat_id_ = 1;
    int next_prod_id_ = 1;

    bool categoryExists(int id) const {
        for (const auto& cat : categories_) {
            if (cat.id == id) return true;
        }
        return false;
    }

public:
    int addCategory(const std::string& name) {
        int id = next_cat_id_++;
        categories_.push_back({id, name});
        return id;
    }

    int addProduct(const std::string& name, double price, int category_id) {
        if (!categoryExists(category_id)) {
            throw std::invalid_argument("No category");
        }
        int id = next_prod_id_++;
        products_.push_back({id, name, price, category_id});
        return id;
    }

    std::vector<Product> productsByCategory(int category_id) const {
        std::vector<Product> res;
        for (const auto& prod : products_) {
            if (prod.category_id == category_id) {
                res.push_back(prod);
            }
        }
        return res;
    }

    void setProductCategory(int product_id, int new_category_id) {
        if (!categoryExists(new_category_id)) {
            throw std::invalid_argument("No category");
        }
        for (auto& prod : products_) {
            if (prod.id == product_id) {
                prod.category_id = new_category_id;
                return;
            }
        }
        throw std::runtime_error("No product");
    }

    void deleteCategory(int category_id) {
        for (std::size_t idx = 0; idx < products_.size();) {
            if (products_[idx].category_id == category_id) {
                products_.erase(products_.begin() + static_cast<long>(idx));
            } else {
                ++idx;
            }
        }
        for (std::size_t idx = 0; idx < categories_.size(); ++idx) {
            if (categories_[idx].id == category_id) {
                categories_.erase(categories_.begin() + static_cast<long>(idx));
                return;
            }
        }
    }
};

int main() {
    StoreOrm db;
    int books_id = db.addCategory("Books");
    int tech_id = db.addCategory("Tech");

    int guide_id = db.addProduct("C++ Guide", 40.0, books_id);
    int orm_id = db.addProduct("ORM Basics", 50.0, books_id);
    db.addProduct("Mouse", 25.0, tech_id);

    assert(db.productsByCategory(books_id).size() == 2);
    assert(db.productsByCategory(tech_id).size() == 1);

    db.setProductCategory(orm_id, tech_id);
    assert(db.productsByCategory(books_id).size() == 1);
    assert(db.productsByCategory(tech_id).size() == 2);

    db.deleteCategory(tech_id);
    assert(db.productsByCategory(tech_id).empty());
    assert(db.productsByCategory(books_id).size() == 1);
    assert(db.productsByCategory(books_id)[0].id == guide_id);

    std::cout << "OK\n";
    return 0;
}
