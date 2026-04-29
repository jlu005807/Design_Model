#pragma once
#include <string>
#include <vector>

/*
 * Order 数据类（仅保存数据）
 *
 * 说明（摘自 README 的分析）：
 * - 单一职责（SRP）：Order 在重构后仅作为数据载体，不负责计算、持久化或发送邮件。
 * - 通过把计算、持久化、邮件分离到 `OrderCalculator` / `OrderRepository` / `EmailService`，提高可测试性与可维护性。
 */

class Order {
public:
    // 订单项（简单 POD 结构）
    struct Item { std::string name; double price; int qty; };

    // 添加商品到订单（不会触发持久化或其他副作用）
    void addItem(const std::string& name, double price, int qty);

    // 访问订单项（只读）
    const std::vector<Item>& getItems() const;

private:
    // 内部存储：Order 负责自身数据的管理
    std::vector<Item> items_;
};
