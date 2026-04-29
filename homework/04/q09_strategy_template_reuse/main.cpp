#include <iomanip>
#include <cmath>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

// 题意第1问：策略中存在大量公共逻辑 -> 抽取到抽象基类
class PricingStrategy {
public:
    virtual ~PricingStrategy() = default;
    virtual double compute(double basePrice) = 0;
    virtual std::string name() const = 0;
};

// 题意第2问：实现步骤固定，仅局部不同 -> 引入模板方法
class ReusableTemplateStrategy : public PricingStrategy {
public:
    double compute(double basePrice) final {
        double validPrice = validate(basePrice);
        beforeCalculate(validPrice);
        double result = doCalculate(validPrice);  // 变化点
        return normalize(result);
    }

protected:
    virtual double doCalculate(double basePrice) = 0;

    double validate(double p) {
        if (p < 0) return 0;
        return p;
    }

    void beforeCalculate(double p) {
        std::cout << "[日志] " << name() << " 开始计算，原价=" << p << "\n";
    }

    double normalize(double p) {
        // 公共收口：保留两位小数
        return std::round(p * 100.0) / 100.0;
    }
};

class StrategyA : public ReusableTemplateStrategy {
public:
    std::string name() const override { return "算法A(8折)"; }

protected:
    double doCalculate(double basePrice) override {
        return basePrice * 0.8;
    }
};

class StrategyB : public ReusableTemplateStrategy {
public:
    std::string name() const override { return "算法B(减20)"; }

protected:
    double doCalculate(double basePrice) override {
        return basePrice - 20;
    }
};

int main() {
    std::vector<std::shared_ptr<PricingStrategy>> list;
    list.push_back(std::make_shared<StrategyA>());
    list.push_back(std::make_shared<StrategyB>());

    double price = 199.0;
    std::cout << std::fixed << std::setprecision(2);
    for (const auto& strategy : list) {
        std::cout << strategy->name() << " => " << strategy->compute(price) << "\n";
    }

    return 0;
}

