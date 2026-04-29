# 第3题：饮料配料计价系统

## 1. 所选择的设计模式
装饰器模式（Decorator）。

说明：饮料作为基础组件，配料作为装饰器可动态叠加，最终价格由“基础饮料 + 多个配料”组合得到，满足灵活扩展。

## 2. 类图
```mermaid
classDiagram
    class Beverage {
      <<interface>>
      +description() string
      +cost() double
    }
    class MilkTea
    class MilkShake
    class Coffee

    class CondimentDecorator {
      <<abstract>>
      -beverage:Beverage
    }
    class Strawberry
    class Pudding
    class Cheese

    Beverage <|.. MilkTea
    Beverage <|.. MilkShake
    Beverage <|.. Coffee
    Beverage <|-- CondimentDecorator
    CondimentDecorator <|-- Strawberry
    CondimentDecorator <|-- Pudding
    CondimentDecorator <|-- Cheese
    CondimentDecorator --> Beverage
```

## 3. 核心代码
```cpp
class CondimentDecorator : public Beverage {
public:
    explicit CondimentDecorator(std::shared_ptr<Beverage> beverage)
        : beverage_(std::move(beverage)) {}
protected:
    std::shared_ptr<Beverage> beverage_;
};

class Strawberry : public CondimentDecorator {
public:
    double cost() const override { return beverage_->cost() + 2.0; }
};
```

完整实现见 `main.cpp`（含中文注释）。
