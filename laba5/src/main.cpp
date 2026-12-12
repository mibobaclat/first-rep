#include <cmath>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

class PaymentTerminal {
public:
    virtual ~PaymentTerminal() = default;
    virtual void charge(double amount) const = 0;
};

class LegacyTapPos {
public:
    void runContactless(int cents) const {
        std::cout << "Legacy POS charged " << cents << " cents\n";
    }
};

class TapPosAdapter : public PaymentTerminal {
    LegacyTapPos legacy_pos_;

public:
    void charge(double amount) const override {
        int cents = static_cast<int>(std::llround(amount * 100.0));
        legacy_pos_.runContactless(cents);
    }
};

class DispatchChannel {
public:
    virtual ~DispatchChannel() = default;
    virtual void send(const std::string& text) const = 0;
};

class TelegramChannel : public DispatchChannel {
public:
    void send(const std::string& text) const override {
        std::cout << "[Telegram] " << text << "\n";
    }
};

class CounterScreenChannel : public DispatchChannel {
public:
    void send(const std::string& text) const override {
        std::cout << "[CounterScreen] " << text << "\n";
    }
};

class TaproomNotice {
protected:
    std::unique_ptr<DispatchChannel> channel_;

public:
    explicit TaproomNotice(std::unique_ptr<DispatchChannel> ch)
        : channel_(std::move(ch)) {}

    virtual ~TaproomNotice() = default;
    virtual void publish(const std::string& info) const = 0;
};

class KegAlertNotice : public TaproomNotice {
public:
    using TaproomNotice::TaproomNotice;

    void publish(const std::string& info) const override {
        channel_->send("KEG ALERT: " + info);
    }
};

class KegStockSource {
public:
    virtual ~KegStockSource() = default;
    virtual std::string fetchKegInfo() = 0;
};

class WarehouseKegSource : public KegStockSource {
    std::string keg_code_;
    bool synced_ = false;

    void syncFromWarehouse() {
        std::cout << "Syncing keg data from warehouse for " << keg_code_ << "...\n";
        synced_ = true;
    }

public:
    explicit WarehouseKegSource(std::string code) : keg_code_(std::move(code)) {}

    std::string fetchKegInfo() override {
        if (!synced_) {
            syncFromWarehouse();
        }
        return "KEG_INFO[" + keg_code_ + ": IPA 30L]";
    }
};

class CachedKegProxy : public KegStockSource {
    std::string keg_code_;
    std::unique_ptr<WarehouseKegSource> real_source_;
    std::string cached_info_;

public:
    explicit CachedKegProxy(std::string code) : keg_code_(std::move(code)) {}

    std::string fetchKegInfo() override {
        if (cached_info_.empty()) {
            if (!real_source_) {
                real_source_ = std::make_unique<WarehouseKegSource>(keg_code_);
            }
            cached_info_ = real_source_->fetchKegInfo();
        } else {
            std::cout << "Serving cached keg info for " << keg_code_ << "\n";
        }
        return cached_info_;
    }
};

int main() {
    std::unique_ptr<PaymentTerminal> terminal = std::make_unique<TapPosAdapter>();
    terminal->charge(14.50);

    KegAlertNotice tg_alert(std::make_unique<TelegramChannel>());
    tg_alert.publish("Stout keg #3 almost empty");

    KegAlertNotice screen_alert(std::make_unique<CounterScreenChannel>());
    screen_alert.publish("Fresh lager tapped");

    CachedKegProxy keg("KEG-IPA-07");
    std::cout << keg.fetchKegInfo() << "\n";
    std::cout << keg.fetchKegInfo() << "\n";

    return 0;
}
