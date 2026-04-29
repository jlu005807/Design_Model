#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

// 接收者：真正做菜的人
class Chef {
public:
    explicit Chef(std::string name) : name_(std::move(name)) {}

    void cook(const std::string& dish) {
        std::cout << "厨师 " << name_ << " 正在制作：" << dish << "\n";
    }

private:
    std::string name_;
};

// 命令接口
class OrderCommand {
public:
    virtual ~OrderCommand() = default;
    virtual void execute() = 0;
};

// 具体命令：将“点菜请求”封装成对象
class DishOrderCommand : public OrderCommand {
public:
    DishOrderCommand(std::shared_ptr<Chef> chef, std::string dish)
        : chef_(std::move(chef)), dish_(std::move(dish)) {}

    void execute() override {
        chef_->cook(dish_);
    }

private:
    std::shared_ptr<Chef> chef_;
    std::string dish_;
};

// 调用者：服务员
class Waiter {
public:
    void takeOrder(std::shared_ptr<OrderCommand> cmd) {
        orders_.push_back(std::move(cmd));
    }

    void notifyKitchen() {
        std::cout << "服务员：已通知后厨开始做菜。\n";
        for (const auto& cmd : orders_) {
            cmd->execute();
        }
        orders_.clear();
    }

private:
    std::vector<std::shared_ptr<OrderCommand>> orders_;
};

// 客户端：顾客
class Customer {
public:
    Customer(std::string name, std::shared_ptr<Waiter> waiter)
        : name_(std::move(name)), waiter_(std::move(waiter)) {}

    void orderDish(const std::string& dish, const std::shared_ptr<Chef>& chef) {
        std::cout << "顾客 " << name_ << " 点菜：" << dish << "\n";
        waiter_->takeOrder(std::make_shared<DishOrderCommand>(chef, dish));
    }

private:
    std::string name_;
    std::shared_ptr<Waiter> waiter_;
};

int main() {
    auto waiter = std::make_shared<Waiter>();
    auto chefA = std::make_shared<Chef>("张师傅");
    auto chefB = std::make_shared<Chef>("李师傅");

    Customer c1("顾客A", waiter);
    c1.orderDish("宫保鸡丁", chefA);
    c1.orderDish("番茄炒蛋", chefB);

    Customer c2("顾客B", waiter);
    c2.orderDish("鱼香肉丝", chefA);

    waiter->notifyKitchen();
    return 0;
}
