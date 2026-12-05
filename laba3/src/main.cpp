#include <iostream>
#include <memory>
#include <string>
#include <vector>

// 1. SINGLETON
class ShopConfig {
private:
    double taxRate = 0.09;
    ShopConfig() = default;

public:
    ShopConfig(const ShopConfig&) = delete;
    ShopConfig& operator=(const ShopConfig&) = delete;

    static ShopConfig& getInstance() {
        static ShopConfig instance;
        return instance;
    }

    void setTaxRate(double rate) { taxRate = rate; }
    double getTaxRate() const { return taxRate; }
};

// 2. FACTORY METHOD
class Drink {
public:
    virtual ~Drink() = default;
    virtual std::string name() const = 0;
    virtual double price() const = 0;
};

class Espresso : public Drink {
public:
    std::string name() const override { return "Espresso"; }
    double price() const override { return 2.50; }
};

class MatchaLatte : public Drink {
public:
    std::string name() const override { return "Matcha Latte"; }
    double price() const override { return 4.20; }
};

class DrinkCreator {
public:
    virtual ~DrinkCreator() = default;
    virtual std::unique_ptr<Drink> createDrink() const = 0;
};

class EspressoCreator : public DrinkCreator {
public:
    std::unique_ptr<Drink> createDrink() const override {
        return std::make_unique<Espresso>();
    }
};

class MatchaCreator : public DrinkCreator {
public:
    std::unique_ptr<Drink> createDrink() const override {
        return std::make_unique<MatchaLatte>();
    }
};

// 3. ABSTRACT FACTORY
class SeasonalDrink {
public:
    virtual ~SeasonalDrink() = default;
    virtual std::string serve() const = 0;
};

class Dessert {
public:
    virtual ~Dessert() = default;
    virtual std::string serve() const = 0;
};

class IcedTea : public SeasonalDrink {
public:
    std::string serve() const override { return "Iced Tea"; }
};

class Gelato : public Dessert {
public:
    std::string serve() const override { return "Pistachio Gelato"; }
};

class MulledCider : public SeasonalDrink {
public:
    std::string serve() const override { return "Hot Mulled Cider"; }
};

class ApplePie : public Dessert {
public:
    std::string serve() const override { return "Warm Apple Pie"; }
};

class SeasonalComboFactory {
public:
    virtual ~SeasonalComboFactory() = default;
    virtual std::unique_ptr<SeasonalDrink> createDrink() const = 0;
    virtual std::unique_ptr<Dessert> createDessert() const = 0;
};

class SummerComboFactory : public SeasonalComboFactory {
public:
    std::unique_ptr<SeasonalDrink> createDrink() const override {
        return std::make_unique<IcedTea>();
    }
    std::unique_ptr<Dessert> createDessert() const override {
        return std::make_unique<Gelato>();
    }
};

class WinterComboFactory : public SeasonalComboFactory {
public:
    std::unique_ptr<SeasonalDrink> createDrink() const override {
        return std::make_unique<MulledCider>();
    }
    std::unique_ptr<Dessert> createDessert() const override {
        return std::make_unique<ApplePie>();
    }
};

// 4. BUILDER
struct Order {
    std::string customerName;
    std::vector<std::string> items;
    bool takeAway = false;
    std::string note;

    void print() const {
        std::cout << "Customer: " << customerName
                  << (takeAway ? " [take-away]" : " [dine-in]") << "\n";
        for (const auto& item : items) {
            std::cout << "  - " << item << "\n";
        }
        if (!note.empty()) {
            std::cout << "Note: " << note << "\n";
        }
    }
};

class OrderBuilder {
private:
    Order order;

public:
    explicit OrderBuilder(const std::string& customer) {
        order.customerName = customer;
    }

    OrderBuilder& addItem(const std::string& item) {
        order.items.push_back(item);
        return *this;
    }

    OrderBuilder& setTakeAway(bool value) {
        order.takeAway = value;
        return *this;
    }

    OrderBuilder& addNote(const std::string& text) {
        order.note = text;
        return *this;
    }

    Order build() {
        return order;
    }
};

int main() {
    ShopConfig::getInstance().setTaxRate(0.10);
    std::cout << "Tax rate: " << (ShopConfig::getInstance().getTaxRate() * 100) << "%\n\n";

    EspressoCreator espressoCreator;
    MatchaCreator matchaCreator;
    auto d1 = espressoCreator.createDrink();
    auto d2 = matchaCreator.createDrink();
    std::cout << "Drinks: " << d1->name() << " (" << d1->price() << "), "
              << d2->name() << " (" << d2->price() << ")\n\n";

    std::unique_ptr<SeasonalComboFactory> combo = std::make_unique<WinterComboFactory>();
    std::cout << "Winter combo: " << combo->createDrink()->serve()
              << " + " << combo->createDessert()->serve() << "\n\n";

    Order order = OrderBuilder("Anna")
                      .addItem(d2->name())
                      .addItem("Croissant")
                      .setTakeAway(true)
                      .addNote("No sugar")
                      .build();
    order.print();

    return 0;
}
