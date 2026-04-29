# 第2题：快餐店点餐游戏设计

## 1. 所选择的设计模式
命令模式（Command）。

说明：顾客点菜请求封装为命令对象，服务员作为调用者统一收集并触发，厨师作为接收者执行具体做菜动作，可灵活支持多顾客、多菜品、多厨师。

## 2. 类图
```mermaid
classDiagram
    class Chef {
      +cook(dish:string) void
    }
    class OrderCommand {
      <<interface>>
      +execute() void
    }
    class DishOrderCommand
    class Waiter {
      +takeOrder(cmd) void
      +notifyKitchen() void
    }
    class Customer {
      +orderDish(dish, chef) void
    }

    OrderCommand <|.. DishOrderCommand
    DishOrderCommand --> Chef
    Waiter --> OrderCommand
    Customer --> Waiter
```

## 3. 核心代码
```cpp
class DishOrderCommand : public OrderCommand {
public:
    void execute() override {
        chef_->cook(dish_);
    }
};

void Waiter::notifyKitchen() {
    for (const auto& cmd : orders_) {
        cmd->execute();
    }
}
```

完整实现见 `main.cpp`（含中文注释）。
