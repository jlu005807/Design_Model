#include <iostream>
#include <memory>
#include <stdexcept>

// 策略接口：定义统一的计算行为
class OperationStrategy {
public:
    virtual ~OperationStrategy() = default;
    virtual double calculate(int a, int b) const = 0;
};

class AddStrategy : public OperationStrategy {
public:
    double calculate(int a, int b) const override { return static_cast<double>(a + b); }
};

class SubtractStrategy : public OperationStrategy {
public:
    double calculate(int a, int b) const override { return static_cast<double>(a - b); }
};

class MultiplyStrategy : public OperationStrategy {
public:
    double calculate(int a, int b) const override { return static_cast<double>(a * b); }
};

class DivideStrategy : public OperationStrategy {
public:
    double calculate(int a, int b) const override {
        if (b == 0) {
            throw std::invalid_argument("除数不能为 0");
        }
        return static_cast<double>(a) / static_cast<double>(b);
    }
};

// 简单工厂：根据运算符选择具体策略
class StrategyFactory {
public:
    static std::unique_ptr<OperationStrategy> create(char op) {
        switch (op) {
            case '+': return std::make_unique<AddStrategy>();
            case '-': return std::make_unique<SubtractStrategy>();
            case '*': return std::make_unique<MultiplyStrategy>();
            case '/': return std::make_unique<DivideStrategy>();
            default: throw std::invalid_argument("不支持的运算符");
        }
    }
};

// 上下文：持有并调用当前策略
class CalculatorContext {
public:
    void setStrategy(std::unique_ptr<OperationStrategy> strategy) {
        strategy_ = std::move(strategy);
    }

    double execute(int a, int b) const {
        if (!strategy_) {
            throw std::logic_error("策略尚未设置");
        }
        return strategy_->calculate(a, b);
    }

private:
    std::unique_ptr<OperationStrategy> strategy_;
};

int main() {
    int a = 0;
    int b = 0;
    char op = '+';

    std::cout << "请输入：整数a 整数b 运算符(+-*/)\n";
    std::cin >> a >> b >> op;

    try {
        CalculatorContext context;
        context.setStrategy(StrategyFactory::create(op));
        std::cout << "计算结果: " << context.execute(a, b) << std::endl;
    } catch (const std::exception& ex) {
        std::cerr << "错误: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}
