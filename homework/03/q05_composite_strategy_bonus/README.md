# 第5题：灵活奖金计算系统

## 1. 所选择的设计模式
组合模式（Composite） + 策略模式（Strategy）。

说明：
- 组合模式用于组织“奖金项/奖金包”层次结构，支持岗位按需组装奖金类别。
- 策略模式用于封装计算规则，便于调整比例或替换复杂算法。

## 2. 类图
```mermaid
classDiagram
    class BonusStrategy {
      <<interface>>
      +calculate(base:double) double
    }
    class PercentageStrategy

    class BonusComponent {
      <<interface>>
      +calculate(data:DataMap) double
      +print(depth:int) void
    }
    class BonusItem
    class BonusPackage

    BonusStrategy <|.. PercentageStrategy
    BonusComponent <|.. BonusItem
    BonusComponent <|.. BonusPackage
    BonusItem --> BonusStrategy
    BonusPackage --> BonusComponent
```

## 3. 核心代码
```cpp
class BonusItem : public BonusComponent {
public:
    double calculate(const DataMap& data) const override {
        double base = data.count(dataKey_) ? data.at(dataKey_) : 0.0;
        return strategy_->calculate(base);
    }
};

class BonusPackage : public BonusComponent {
public:
    double calculate(const DataMap& data) const override {
        double sum = 0.0;
        for (const auto& item : items_) sum += item->calculate(data);
        return sum;
    }
};
```

完整实现见 `main.cpp`（含中文注释）。
