# 第1题：计算器程序重构

## 题目描述

**题目描述：**
小王正在编写一个简单的计算器程序，要求输入两个整数和运算符号（加、减、乘、除），输出计算结果。小王用面向过程方法编写了下面的代码。请采用面向对象方法通过恰当的设计模式对小王的代码进行重构。

**原代码：**
```cpp
int main() { 
    int numa, numb; 
    char oper; 
    double result; 
    cin >> numa >> numb; 
    cin >> oper; 
    switch(oper) { 
        case '+': result = numa + numb; break; 
        case '-': result = numa - numb; break; 
        case '*': result = numa * numb; break; 
        case '/': result = numa / (double)numb; break; 
    } 
    cout << result;
}
```

**要求：**
1. 写出所选择的设计模式
2. 画出类图
3. 给出核心代码

## 1. 所选择的设计模式
策略模式（Strategy）。

说明：把“加减乘除”封装成可替换的策略类，避免在 `main` 中写大段 `switch` 业务逻辑，便于后续扩展新运算。

## 2. 类图
```mermaid
classDiagram
    class OperationStrategy {
      <<interface>>
      +calculate(a:int, b:int) double
    }
    class AddStrategy
    class SubtractStrategy
    class MultiplyStrategy
    class DivideStrategy
    class StrategyFactory {
      +create(op:char) OperationStrategy
    }
    class CalculatorContext {
      -strategy: OperationStrategy
      +setStrategy(strategy)
      +execute(a:int, b:int) double
    }

    OperationStrategy <|.. AddStrategy
    OperationStrategy <|.. SubtractStrategy
    OperationStrategy <|.. MultiplyStrategy
    OperationStrategy <|.. DivideStrategy
    StrategyFactory --> OperationStrategy
    CalculatorContext --> OperationStrategy
```

## 3. 核心代码
```cpp
class OperationStrategy {
public:
    virtual ~OperationStrategy() = default;
    virtual double calculate(int a, int b) const = 0;
};

class CalculatorContext {
public:
    void setStrategy(std::unique_ptr<OperationStrategy> strategy) {
        strategy_ = std::move(strategy);
    }
    double execute(int a, int b) const { return strategy_->calculate(a, b); }
private:
    std::unique_ptr<OperationStrategy> strategy_;
};
```

完整实现见 `main.cpp`（含中文注释）。
