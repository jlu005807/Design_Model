#include "Order.h"

/*
 * Order.cpp
 * 简单的数据访问/修改实现：不包含业务逻辑（计算/持久化/发送邮件）
 */

void Order::addItem(const std::string& name, double price, int qty) {
    // 将条目以值语义存入内部容器；这里不做额外处理，保持数据类的单一职责
    items_.push_back({name, price, qty});
}

const std::vector<Order::Item>& Order::getItems() const {
    // 直接返回对内部容器的只读引用，供 OrderCalculator 等只读使用
    return items_;
}
