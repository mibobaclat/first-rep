#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

struct IAudit {
    virtual ~IAudit() = default;
    virtual void log(const std::string& msg) = 0;
};

class BankAccount {
    std::string number_;
    double balance_;
    IAudit* audit_;

public:
    BankAccount(std::string acc_num, double initial = 0.0, IAudit* audit = nullptr)
        : number_(std::move(acc_num)), balance_(initial), audit_(audit) {
        if (balance_ < 0.0) throw std::invalid_argument("Negative balance");
    }

    void deposit(double amount) {
        if (amount <= 0.0) throw std::invalid_argument("Invalid deposit");
        balance_ += amount;
        if (audit_) audit_->log("deposit");
    }

    void withdraw(double amount) {
        if (amount <= 0.0) throw std::invalid_argument("Invalid withdraw");
        if (amount > balance_) throw std::invalid_argument("Insufficient funds");
        balance_ -= amount;
        if (audit_) audit_->log("withdraw");
    }

    double getBalance() const { return balance_; }
};

struct FakeAudit : IAudit {
    std::vector<std::string> events;
    void log(const std::string& msg) override { events.push_back(msg); }
};

template <typename Fn>
bool checkInvalidArg(Fn fn, const std::string& expected = "") {
    try {
        fn();
        return false;
    } catch (const std::invalid_argument& ex) {
        return expected.empty() || expected == ex.what();
    }
}

int main() {
    BankAccount acc1("ACC-1");
    assert(acc1.getBalance() == 0.0);

    FakeAudit audit;
    BankAccount acc2("ACC-2", 100.0, &audit);
    assert(acc2.getBalance() == 100.0);
    assert(checkInvalidArg([] { BankAccount("ACC-BAD", -10.0); }));

    acc2.deposit(50.0);
    assert(acc2.getBalance() == 150.0);
    assert(checkInvalidArg([&] { acc2.deposit(0.0); }));
    assert(checkInvalidArg([&] { acc2.deposit(-5.0); }));

    acc2.withdraw(40.0);
    assert(acc2.getBalance() == 110.0);
    assert(checkInvalidArg([&] { acc2.withdraw(200.0); }, "Insufficient funds"));
    assert(checkInvalidArg([&] { acc2.withdraw(0.0); }));
    assert(checkInvalidArg([&] { acc2.withdraw(-1.0); }));

    assert(acc2.getBalance() == 110.0);
    assert(audit.events.size() == 2);
    assert(audit.events[0] == "deposit");
    assert(audit.events[1] == "withdraw");

    std::cout << "OK\n";
    return 0;
}
