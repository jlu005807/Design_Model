# 第8题：电商支付渠道接入

## 1. 所选择的设计模式
适配器模式（Adapter）。

说明：不修改系统既有支付接口 `pay(double amount)`，通过适配器转换各支付渠道参数和调用方式，支持后续新增渠道。

## 2. 类图
```mermaid
classDiagram
    class Payment {
      <<interface>>
      +pay(amount:double) bool
    }
    class AliPaySDK
    class WeChatPaySDK
    class UnionPaySDK
    class AliPayAdapter
    class WeChatPayAdapter
    class UnionPayAdapter

    Payment <|.. AliPayAdapter
    Payment <|.. WeChatPayAdapter
    Payment <|.. UnionPayAdapter
    AliPayAdapter --> AliPaySDK
    WeChatPayAdapter --> WeChatPaySDK
    UnionPayAdapter --> UnionPaySDK
```

## 3. 核心代码
```cpp
class WeChatPayAdapter : public Payment {
public:
    bool pay(double amount) override {
        return sdk_->unifiedOrder(static_cast<int>(amount * 100));
    }
private:
    std::unique_ptr<WeChatPaySDK> sdk_;
};
```

完整实现见 `main.cpp`（含中文注释）。
