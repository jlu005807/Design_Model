#include <iostream>
#include <memory>
#include <string>
#include <vector>

// 系统统一支付接口（目标接口）
class Payment {
public:
    virtual ~Payment() = default;
    virtual bool pay(double amount) = 0;
};

// 第三方接口1：支付宝
class AliPaySDK {
public:
    bool makeTrade(double amountYuan) {
        std::cout << "[支付宝] 交易金额(元): " << amountYuan << "\n";
        return true;
    }
};

// 第三方接口2：微信支付
class WeChatPaySDK {
public:
    bool unifiedOrder(int amountFen) {
        std::cout << "[微信支付] 交易金额(分): " << amountFen << "\n";
        return true;
    }
};

// 第三方接口3：银联
class UnionPaySDK {
public:
    bool payByCent(long amountCent, const std::string& currency) {
        std::cout << "[银联] 金额(" << currency << "): " << amountCent << "\n";
        return true;
    }
};

class AliPayAdapter : public Payment {
public:
    AliPayAdapter() : sdk_(std::make_unique<AliPaySDK>()) {}

    bool pay(double amount) override {
        return sdk_->makeTrade(amount);
    }

private:
    std::unique_ptr<AliPaySDK> sdk_;
};

class WeChatPayAdapter : public Payment {
public:
    WeChatPayAdapter() : sdk_(std::make_unique<WeChatPaySDK>()) {}

    bool pay(double amount) override {
        return sdk_->unifiedOrder(static_cast<int>(amount * 100));
    }

private:
    std::unique_ptr<WeChatPaySDK> sdk_;
};

class UnionPayAdapter : public Payment {
public:
    UnionPayAdapter() : sdk_(std::make_unique<UnionPaySDK>()) {}

    bool pay(double amount) override {
        return sdk_->payByCent(static_cast<long>(amount * 100), "CNY");
    }

private:
    std::unique_ptr<UnionPaySDK> sdk_;
};

int main() {
    std::vector<std::unique_ptr<Payment>> channels;
    channels.push_back(std::make_unique<AliPayAdapter>());
    channels.push_back(std::make_unique<WeChatPayAdapter>());
    channels.push_back(std::make_unique<UnionPayAdapter>());

    for (auto& channel : channels) {
        channel->pay(128.5);
    }

    return 0;
}
