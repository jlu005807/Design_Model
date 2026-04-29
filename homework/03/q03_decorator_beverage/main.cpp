#include <iostream>
#include <memory>
#include <string>

// 抽象组件：饮料
class Beverage {
public:
    virtual ~Beverage() = default;
    virtual std::string description() const = 0;
    virtual double cost() const = 0;
};

class MilkTea : public Beverage {
public:
    std::string description() const override { return "奶茶"; }
    double cost() const override { return 8.0; }
};

class MilkShake : public Beverage {
public:
    std::string description() const override { return "奶昔"; }
    double cost() const override { return 9.0; }
};

class Coffee : public Beverage {
public:
    std::string description() const override { return "咖啡"; }
    double cost() const override { return 10.0; }
};

// 抽象装饰器：配料
class CondimentDecorator : public Beverage {
public:
    explicit CondimentDecorator(std::shared_ptr<Beverage> beverage)
        : beverage_(std::move(beverage)) {}

protected:
    std::shared_ptr<Beverage> beverage_;
};

class Strawberry : public CondimentDecorator {
public:
    using CondimentDecorator::CondimentDecorator;
    std::string description() const override {
        return beverage_->description() + " + 草莓";
    }
    double cost() const override { return beverage_->cost() + 2.0; }
};

class Pudding : public CondimentDecorator {
public:
    using CondimentDecorator::CondimentDecorator;
    std::string description() const override {
        return beverage_->description() + " + 布丁";
    }
    double cost() const override { return beverage_->cost() + 3.0; }
};

class Cheese : public CondimentDecorator {
public:
    using CondimentDecorator::CondimentDecorator;
    std::string description() const override {
        return beverage_->description() + " + 芝士雪酪";
    }
    double cost() const override { return beverage_->cost() + 4.0; }
};

int main() {
    std::shared_ptr<Beverage> drink1 = std::make_shared<MilkTea>();
    drink1 = std::make_shared<Strawberry>(drink1);

    std::shared_ptr<Beverage> drink2 = std::make_shared<Coffee>();
    drink2 = std::make_shared<Cheese>(drink2);
    drink2 = std::make_shared<Pudding>(drink2);

    std::cout << drink1->description() << "，价格: " << drink1->cost() << " 元\n";
    std::cout << drink2->description() << "，价格: " << drink2->cost() << " 元\n";

    return 0;
}
