# 第8题：电影院售票系统

## 1. 所选择的设计模式
策略模式（Strategy）。

说明：将学生折扣、儿童折扣、会员折扣封装为独立策略，运行时按用户类型切换策略，后续可无侵入扩展新优惠规则。

## 2. 类图
```mermaid
classDiagram
    class DiscountStrategy {
      <<interface>>
      +apply(originalPrice,user) double
      +name() string
    }
    class StudentDiscount
    class ChildDiscount
    class MemberDiscount
    class TicketPriceContext {
      +setStrategy(strategy) void
      +calculate(originalPrice,user) double
    }

    DiscountStrategy <|.. StudentDiscount
    DiscountStrategy <|.. ChildDiscount
    DiscountStrategy <|.. MemberDiscount
    TicketPriceContext --> DiscountStrategy
```

## 3. 核心代码
```cpp
class TicketPriceContext {
public:
    void setStrategy(std::shared_ptr<DiscountStrategy> strategy) {
        strategy_ = std::move(strategy);
    }
    double calculate(double originalPrice, UserInfo& user) const {
        return strategy_->apply(originalPrice, user);
    }
};
```

完整实现见 `main.cpp`（含中文注释）。
