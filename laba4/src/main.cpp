#include <iostream>
#include <memory>
#include <string>
#include <vector>

struct OrderItem {
    std::string title;
    double price = 0.0;
    int quantity = 1;
    bool inStock = true;
};

struct ShopOrder {
    std::string id;
    double subtotal = 0.0;
    bool paymentAuthorized = false;
    std::vector<OrderItem> items;
};

// Strategy
class ShippingStrategy {
public:
    virtual ~ShippingStrategy() = default;
    virtual std::string name() const = 0;
    virtual double calculate(double subtotal) const = 0;
};

// Strategy
class StandardShipping : public ShippingStrategy {
public:
    std::string name() const override { return "Standard"; }
    double calculate(double subtotal) const override {
        return subtotal >= 50.0 ? 0.0 : 5.0;
    }
};

// Strategy
class ExpressShipping : public ShippingStrategy {
public:
    std::string name() const override { return "Express"; }
    double calculate(double subtotal) const override {
        return 12.0 + subtotal * 0.05;
    }
};

// Strategy
class CheckoutCalculator {
private:
    std::unique_ptr<ShippingStrategy> strategy;

public:
    explicit CheckoutCalculator(std::unique_ptr<ShippingStrategy> initial)
        : strategy(std::move(initial)) {}

    void setStrategy(std::unique_ptr<ShippingStrategy> next) {
        strategy = std::move(next);
    }

    double totalWithShipping(double subtotal) const {
        if (!strategy) {
            return subtotal;
        }
        return subtotal + strategy->calculate(subtotal);
    }

    std::string strategyName() const {
        return strategy ? strategy->name() : "None";
    }
};

// Chain of Responsibility
class OrderHandler {
private:
    std::unique_ptr<OrderHandler> next;

protected:
    virtual bool process(const ShopOrder& order) const = 0;

public:
    virtual ~OrderHandler() = default;

    OrderHandler* setNext(std::unique_ptr<OrderHandler> handler) {
        next = std::move(handler);
        return next.get();
    }

    bool handle(const ShopOrder& order) const {
        if (!process(order)) {
            return false;
        }
        if (next) {
            return next->handle(order);
        }
        return true;
    }
};

// Chain of Responsibility
class StockHandler : public OrderHandler {
protected:
    bool process(const ShopOrder& order) const override {
        for (const auto& item : order.items) {
            if (!item.inStock) {
                std::cout << "Out of stock: " << item.title << "\n";
                return false;
            }
        }
        std::cout << "Stock ok\n";
        return true;
    }
};

// Chain of Responsibility
class PaymentHandler : public OrderHandler {
protected:
    bool process(const ShopOrder& order) const override {
        if (!order.paymentAuthorized) {
            std::cout << "Payment not authorized\n";
            return false;
        }
        std::cout << "Payment ok\n";
        return true;
    }
};

// Iterator
class ItemIterator {
public:
    virtual ~ItemIterator() = default;
    virtual bool hasNext() const = 0;
    virtual const OrderItem& next() = 0;
};

// Iterator
class OrderItemsCollection {
private:
    std::vector<OrderItem> items;

public:
    void addItem(const OrderItem& item) {
        items.push_back(item);
    }

    std::size_t size() const { return items.size(); }
    const OrderItem& at(std::size_t idx) const { return items.at(idx); }

    class VectorIterator : public ItemIterator {
    private:
        const OrderItemsCollection& collection;
        std::size_t index = 0;

    public:
        explicit VectorIterator(const OrderItemsCollection& col) : collection(col) {}

        bool hasNext() const override {
            return index < collection.size();
        }

        const OrderItem& next() override {
            return collection.at(index++);
        }
    };

    std::unique_ptr<ItemIterator> createIterator() const {
        return std::make_unique<VectorIterator>(*this);
    }
};

int main() {
    OrderItemsCollection bag;
    bag.addItem({"Keyboard", 85.0, 1, true});
    bag.addItem({"Cable", 15.0, 2, true});

    auto it = bag.createIterator();
    double subtotal = 0.0;
    while (it->hasNext()) {
        const OrderItem& item = it->next();
        double lineTotal = item.price * item.quantity;
        subtotal += lineTotal;
        std::cout << item.title << " x" << item.quantity << " = " << lineTotal << "\n";
    }

    CheckoutCalculator checkout(std::make_unique<StandardShipping>());
    std::cout << checkout.strategyName() << ": " << checkout.totalWithShipping(subtotal) << "\n";

    checkout.setStrategy(std::make_unique<ExpressShipping>());
    std::cout << checkout.strategyName() << ": " << checkout.totalWithShipping(subtotal) << "\n";

    ShopOrder order{"ORD-1", subtotal, true, {}};
    for (std::size_t i = 0; i < bag.size(); ++i) {
        order.items.push_back(bag.at(i));
    }

    auto stock = std::make_unique<StockHandler>();
    auto payment = std::make_unique<PaymentHandler>();
    stock->setNext(std::move(payment));

    std::cout << (stock->handle(order) ? "APPROVED" : "DECLINED") << "\n";
    return 0;
}
