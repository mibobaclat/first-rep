#include <iostream>
#include <memory>
#include <string>

// Adapter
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
private:
    LegacyTapPos legacyPos;

public:
    void charge(double amount) const override {
        legacyPos.runContactless(static_cast<int>(amount * 100));
    }
};

// Bridge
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
    std::unique_ptr<DispatchChannel> channel;

public:
    explicit TaproomNotice(std::unique_ptr<DispatchChannel> ch)
        : channel(std::move(ch)) {}
    virtual ~TaproomNotice() = default;
    virtual void publish(const std::string& info) const = 0;
};

class KegAlertNotice : public TaproomNotice {
public:
    using TaproomNotice::TaproomNotice;

    void publish(const std::string& info) const override {
        channel->send("KEG ALERT: " + info);
    }
};

// Proxy
class KegStockSource {
public:
    virtual ~KegStockSource() = default;
    virtual std::string fetchKegInfo() = 0;
};

class WarehouseKegSource : public KegStockSource {
private:
    std::string kegCode;
    bool synced = false;

    void syncFromWarehouse() {
        std::cout << "Syncing keg data from warehouse for " << kegCode << "...\n";
        synced = true;
    }

public:
    explicit WarehouseKegSource(const std::string& code) : kegCode(code) {}

    std::string fetchKegInfo() override {
        if (!synced) {
            syncFromWarehouse();
        }
        return "KEG_INFO[" + kegCode + ": IPA 30L]";
    }
};

class CachedKegProxy : public KegStockSource {
private:
    std::string kegCode;
    std::unique_ptr<WarehouseKegSource> realSource;
    std::string cachedInfo;

public:
    explicit CachedKegProxy(const std::string& code) : kegCode(code) {}

    std::string fetchKegInfo() override {
        if (cachedInfo.empty()) {
            if (!realSource) {
                realSource = std::make_unique<WarehouseKegSource>(kegCode);
            }
            cachedInfo = realSource->fetchKegInfo();
        } else {
            std::cout << "Serving cached keg info for " << kegCode << "\n";
        }
        return cachedInfo;
    }
};

int main() {
    std::unique_ptr<PaymentTerminal> terminal = std::make_unique<TapPosAdapter>();
    terminal->charge(14.50);

    KegAlertNotice tgAlert(std::make_unique<TelegramChannel>());
    tgAlert.publish("Stout keg #3 almost empty");

    KegAlertNotice screenAlert(std::make_unique<CounterScreenChannel>());
    screenAlert.publish("Fresh lager tapped");

    CachedKegProxy keg("KEG-IPA-07");
    std::cout << keg.fetchKegInfo() << "\n";
    std::cout << keg.fetchKegInfo() << "\n";

    return 0;
}
