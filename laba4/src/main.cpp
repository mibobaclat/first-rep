#include <iostream>
#include <memory>
#include <string>
#include <vector>

struct BorderCrossing {
    std::string route;
    double fee = 0.0;
    int migrants = 1;
    bool documentsForged = false;
};

struct SmugglingCase {
    std::string caseId;
    double totalCost = 0.0;
    bool routeCleared = false;
    std::vector<BorderCrossing> crossings;
};

// Strategy
class CrossingFeeStrategy {
public:
    virtual ~CrossingFeeStrategy() = default;
    virtual std::string name() const = 0;
    virtual double calculate(double baseCost) const = 0;
};

class LandRouteStrategy : public CrossingFeeStrategy {
public:
    std::string name() const override { return "LandRoute"; }
    double calculate(double baseCost) const override {
        return baseCost >= 2000.0 ? baseCost * 0.9 : baseCost + 250.0;
    }
};

class SeaRouteStrategy : public CrossingFeeStrategy {
public:
    std::string name() const override { return "SeaRoute"; }
    double calculate(double baseCost) const override {
        return baseCost + 800.0;
    }
};

class SmugglerCalculator {
    std::unique_ptr<CrossingFeeStrategy> strategy;

public:
    explicit SmugglerCalculator(std::unique_ptr<CrossingFeeStrategy> s)
        : strategy(std::move(s)) {}

    void setStrategy(std::unique_ptr<CrossingFeeStrategy> s) {
        strategy = std::move(s);
    }

    double totalWithFee(double baseCost) const {
        return strategy ? strategy->calculate(baseCost) : baseCost;
    }

    std::string modeName() const {
        return strategy ? strategy->name() : "None";
    }
};

// Chain of Responsibility
class CheckpointHandler {
    std::unique_ptr<CheckpointHandler> next;

protected:
    virtual bool check(const SmugglingCase& c) const = 0;

public:
    virtual ~CheckpointHandler() = default;

    CheckpointHandler* setNext(std::unique_ptr<CheckpointHandler> h) {
        next = std::move(h);
        return next.get();
    }

    bool handle(const SmugglingCase& c) const {
        if (!check(c)) return false;
        return next ? next->handle(c) : true;
    }
};

class FakeDocsHandler : public CheckpointHandler {
protected:
    bool check(const SmugglingCase& c) const override {
        for (std::size_t i = 0; i < c.crossings.size(); ++i) {
            if (c.crossings[i].documentsForged) {
                std::cout << "Forged docs on route: " << c.crossings[i].route << "\n";
                return false;
            }
        }
        std::cout << "Docs check passed\n";
        return true;
    }
};

class PatrolZoneHandler : public CheckpointHandler {
protected:
    bool check(const SmugglingCase& c) const override {
        if (!c.routeCleared) {
            std::cout << "Patrol zone active\n";
            return false;
        }
        std::cout << "Patrol zone clear\n";
        return true;
    }
};

// Iterator
class CrossingIterator {
public:
    virtual ~CrossingIterator() = default;
    virtual bool hasNext() const = 0;
    virtual const BorderCrossing& next() = 0;
};

class CrossingList {
    std::vector<BorderCrossing> list;

    class Iter : public CrossingIterator {
        const CrossingList& owner;
        std::size_t pos = 0;

    public:
        explicit Iter(const CrossingList& o) : owner(o) {}
        bool hasNext() const override { return pos < owner.size(); }
        const BorderCrossing& next() override { return owner.at(pos++); }
    };

public:
    void add(const BorderCrossing& item) { list.push_back(item); }
    std::size_t size() const { return list.size(); }
    const BorderCrossing& at(std::size_t i) const { return list.at(i); }

    std::unique_ptr<CrossingIterator> createIterator() const {
        return std::make_unique<Iter>(*this);
    }
};

int main() {
    CrossingList stages;
    stages.add({"Forest-North", 1200.0, 2, false});
    stages.add({"River-South", 900.0, 2, false});

    auto it = stages.createIterator();
    double baseCost = 0.0;
    while (it->hasNext()) {
        const BorderCrossing& st = it->next();
        double lineSum = st.fee * st.migrants;
        baseCost += lineSum;
        std::cout << st.route << " x" << st.migrants << " = " << lineSum << "\n";
    }

    SmugglerCalculator calc(std::make_unique<LandRouteStrategy>());
    std::cout << calc.modeName() << ": " << calc.totalWithFee(baseCost) << "\n";

    calc.setStrategy(std::make_unique<SeaRouteStrategy>());
    std::cout << calc.modeName() << ": " << calc.totalWithFee(baseCost) << "\n";

    SmugglingCase smugglingCase{"CASE-42", baseCost, true, {}};
    for (std::size_t i = 0; i < stages.size(); ++i) {
        smugglingCase.crossings.push_back(stages.at(i));
    }

    auto docsCheck = std::make_unique<FakeDocsHandler>();
    auto patrolCheck = std::make_unique<PatrolZoneHandler>();
    docsCheck->setNext(std::move(patrolCheck));

    std::cout << (docsCheck->handle(smugglingCase) ? "PASSED" : "INTERCEPTED") << "\n";
    return 0;
}
