#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

using DataMap = std::unordered_map<std::string, double>;

// 策略接口：支持奖金公式灵活替换
class BonusStrategy {
public:
    virtual ~BonusStrategy() = default;
    virtual double calculate(double base) const = 0;
};

class PercentageStrategy : public BonusStrategy {
public:
    explicit PercentageStrategy(double rate) : rate_(rate) {}

    double calculate(double base) const override {
        return base * rate_;
    }

private:
    double rate_;
};

// 组合接口：奖金项与奖金包统一抽象
class BonusComponent {
public:
    virtual ~BonusComponent() = default;
    virtual double calculate(const DataMap& data) const = 0;
    virtual void print(int depth = 0) const = 0;
};

class BonusItem : public BonusComponent {
public:
    BonusItem(std::string name,
              std::string dataKey,
              std::shared_ptr<BonusStrategy> strategy)
        : name_(std::move(name)),
          dataKey_(std::move(dataKey)),
          strategy_(std::move(strategy)) {}

    double calculate(const DataMap& data) const override {
        const auto it = data.find(dataKey_);
        const double base = (it == data.end()) ? 0.0 : it->second;
        return strategy_->calculate(base);
    }

    void print(int depth = 0) const override {
        std::cout << std::string(depth * 2, ' ') << "- 奖金项: " << name_ << "\n";
    }

private:
    std::string name_;
    std::string dataKey_;
    std::shared_ptr<BonusStrategy> strategy_;
};

class BonusPackage : public BonusComponent {
public:
    explicit BonusPackage(std::string name) : name_(std::move(name)) {}

    void add(std::shared_ptr<BonusComponent> item) {
        items_.push_back(std::move(item));
    }

    double calculate(const DataMap& data) const override {
        double sum = 0.0;
        for (const auto& item : items_) {
            sum += item->calculate(data);
        }
        return sum;
    }

    void print(int depth = 0) const override {
        std::cout << std::string(depth * 2, ' ') << "[奖金包] " << name_ << "\n";
        for (const auto& item : items_) {
            item->print(depth + 1);
        }
    }

private:
    std::string name_;
    std::vector<std::shared_ptr<BonusComponent>> items_;
};

int main() {
    auto personalSales = std::make_shared<BonusItem>(
        "个人当月业务奖金", "personal_sales", std::make_shared<PercentageStrategy>(0.03));
    auto personalCollection = std::make_shared<BonusItem>(
        "个人当月回款奖金", "personal_collection", std::make_shared<PercentageStrategy>(0.001));
    auto teamSales = std::make_shared<BonusItem>(
        "团队当月业务奖金", "team_sales", std::make_shared<PercentageStrategy>(0.01));

    BonusPackage normalEmployee("普通员工奖金包");
    normalEmployee.add(personalSales);
    normalEmployee.add(personalCollection);

    BonusPackage manager("部门经理奖金包");
    manager.add(personalSales);
    manager.add(personalCollection);
    manager.add(teamSales);

    DataMap data{{"personal_sales", 100000}, {"personal_collection", 50000}, {"team_sales", 500000}};

    normalEmployee.print();
    std::cout << "普通员工总奖金: " << normalEmployee.calculate(data) << "\n\n";

    manager.print();
    std::cout << "部门经理总奖金: " << manager.calculate(data) << "\n";

    return 0;
}
