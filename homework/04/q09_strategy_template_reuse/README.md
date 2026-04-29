# 第9题：策略模式中的复用问题

## 1. 所选择的设计模式
策略模式（Strategy） + 模板方法模式（Template Method）。

## 2. 设计建议
1. 当多个策略存在公共功能时：
将公共功能上移到抽象策略基类（如校验、日志、结果规整），具体策略只实现差异逻辑。

2. 当策略“整体步骤一致，仅局部步骤不同”时：
在抽象层使用模板方法固定流程，把变化步骤定义为抽象钩子，让各策略只覆写变化点。

## 3. 类图
```mermaid
classDiagram
    class PricingStrategy {
      <<interface>>
      +compute(basePrice:double) double
      +name() string
    }
    class ReusableTemplateStrategy {
      <<abstract>>
      +compute(basePrice:double) double
      #doCalculate(basePrice:double) double
      #validate(p:double) double
      #normalize(p:double) double
    }
    class StrategyA
    class StrategyB

    PricingStrategy <|.. ReusableTemplateStrategy
    ReusableTemplateStrategy <|-- StrategyA
    ReusableTemplateStrategy <|-- StrategyB
```

## 4. 核心代码
```cpp
double ReusableTemplateStrategy::compute(double basePrice) {
    double validPrice = validate(basePrice);
    beforeCalculate(validPrice);
    double result = doCalculate(validPrice); // 子类变化点
    return normalize(result);
}
```

完整实现见 `main.cpp`（含中文注释）。
