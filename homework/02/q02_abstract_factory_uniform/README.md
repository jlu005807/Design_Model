# 第2题：校服生产子系统

## 题目描述

**题目描述：**
请为一校服制造厂编写一个校服生产子系统。该工厂可为多家学校生产校服，包括秋季校服和夏季校服。

**产品规格：**
- **秋季校服**：一件长袖上衣 + 一条秋季长裤
- **夏季校服**：一件短袖衬衣 + 一件短袖T恤 + 一条夏季长裤 + 一条短裤

**业务规则：**
- 不同学校校服款式不同
- 需为三所学校（一中、二中、三中）分别生产秋季校服和夏季校服（均码）
- 输入示例："一中+夏季" → 生产一中夏季校服；"一中+秋季" → 生产一中秋季校服

**要求：**

1. 写出所选择的设计模式
2. 画出类图
3. 给出核心代码

## 1. 所选择的设计模式
抽象工厂模式（Abstract Factory）。

说明：每个“学校工厂”负责创建一组相关产品（秋季校服、夏季校服），实现“同一产品族”统一生产。

## 2. 类图
```mermaid
classDiagram
    class AutumnUniform {
      <<interface>>
      +description() string
    }
    class SummerUniform {
      <<interface>>
      +description() string
    }
    class UniformFactory {
      <<interface>>
      +createAutumnUniform() AutumnUniform
      +createSummerUniform() SummerUniform
    }
    class OneMiddleFactory
    class TwoMiddleFactory
    class ThreeMiddleFactory
    class OneMiddleAutumnUniform
    class OneMiddleSummerUniform
    class TwoMiddleAutumnUniform
    class TwoMiddleSummerUniform
    class ThreeMiddleAutumnUniform
    class ThreeMiddleSummerUniform

    UniformFactory <|.. OneMiddleFactory
    UniformFactory <|.. TwoMiddleFactory
    UniformFactory <|.. ThreeMiddleFactory
    AutumnUniform <|.. OneMiddleAutumnUniform
    AutumnUniform <|.. TwoMiddleAutumnUniform
    AutumnUniform <|.. ThreeMiddleAutumnUniform
    SummerUniform <|.. OneMiddleSummerUniform
    SummerUniform <|.. TwoMiddleSummerUniform
    SummerUniform <|.. ThreeMiddleSummerUniform
```

## 3. 核心代码
```cpp
class UniformFactory {
public:
    virtual ~UniformFactory() = default;
    virtual std::unique_ptr<AutumnUniform> createAutumnUniform() const = 0;
    virtual std::unique_ptr<SummerUniform> createSummerUniform() const = 0;
};

class OneMiddleFactory : public UniformFactory {
public:
    std::unique_ptr<AutumnUniform> createAutumnUniform() const override {
        return std::make_unique<OneMiddleAutumnUniform>();
    }
    std::unique_ptr<SummerUniform> createSummerUniform() const override {
        return std::make_unique<OneMiddleSummerUniform>();
    }
};
```

完整实现见 `main.cpp`（含中文注释）。
