#include <iostream>
#include <memory>
#include <string>

struct UserInfo {
    std::string name;
    int age = 0;
    bool isStudent = false;
    bool isMember = false;
    int points = 0;
};

class DiscountStrategy {
public:
    virtual ~DiscountStrategy() = default;
    virtual double apply(double originalPrice, UserInfo& user) = 0;
    virtual std::string name() const = 0;
};

class StudentDiscount : public DiscountStrategy {
public:
    double apply(double originalPrice, UserInfo&) override {
        return originalPrice * 0.7;
    }

    std::string name() const override { return "学生7折"; }
};

class ChildDiscount : public DiscountStrategy {
public:
    double apply(double originalPrice, UserInfo&) override {
        if (originalPrice >= 30) {
            return originalPrice - 15;
        }
        return originalPrice;
    }

    std::string name() const override { return "儿童减15元"; }
};

class MemberDiscount : public DiscountStrategy {
public:
    double apply(double originalPrice, UserInfo& user) override {
        double finalPrice = originalPrice * 0.5;
        // 会员积分：按实付金额累计
        user.points += static_cast<int>(finalPrice);
        return finalPrice;
    }

    std::string name() const override { return "会员5折+积分"; }
};

class TicketPriceContext {
public:
    void setStrategy(std::shared_ptr<DiscountStrategy> strategy) {
        strategy_ = std::move(strategy);
    }

    double calculate(double originalPrice, UserInfo& user) const {
        if (!strategy_) return originalPrice;
        return strategy_->apply(originalPrice, user);
    }

    std::string strategyName() const {
        return strategy_ ? strategy_->name() : "无折扣";
    }

private:
    std::shared_ptr<DiscountStrategy> strategy_;
};

int main() {
    TicketPriceContext ctx;

    UserInfo student{"张三", 20, true, false, 0};
    ctx.setStrategy(std::make_shared<StudentDiscount>());
    std::cout << student.name << " 使用 " << ctx.strategyName()
              << "，票价：" << ctx.calculate(80, student) << " 元\n";

    UserInfo child{"李四", 9, false, false, 0};
    ctx.setStrategy(std::make_shared<ChildDiscount>());
    std::cout << child.name << " 使用 " << ctx.strategyName()
              << "，票价：" << ctx.calculate(45, child) << " 元\n";

    UserInfo member{"王五", 30, false, true, 0};
    ctx.setStrategy(std::make_shared<MemberDiscount>());
    double finalPrice = ctx.calculate(100, member);
    std::cout << member.name << " 使用 " << ctx.strategyName()
              << "，票价：" << finalPrice << " 元，积分：" << member.points << "\n";

    return 0;
}
