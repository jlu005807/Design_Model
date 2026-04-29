/*
 * 程序设计题2：订单系统重构演示客户端入口
 *
 * - 单一职责原则（SRP）被违反：原始 Order 类同时承担订单数据存储、价格计算、持久化及邮件发送，职责过多，难以维护和测试。
 * - 依赖倒置原则（DIP）被违反：原始 Order 直接依赖具体的持久化和邮件实现，导致高层模块依赖底层实现，扩展或替换实现时需修改 Order 类。
 * - 开闭原则（OCP）被违反：要新增持久化方式或邮件提供者必须修改 Order 类，从而不能对修改关闭。
 *
 * 重构要点：
 * - 将计算逻辑抽取为 `OrderCalculator`，使价格计算职责单一化，便于测试与复用。
 * - 提取持久化抽象 `OrderRepository`，并由 `DatabaseOrderRepository` 实现，满足依赖倒置并便于替换实现。
 * - 提取邮件抽象 `EmailService` 并实现 `SmtpEmailService`，使邮件发送独立可替换。
 *
 * 下面的 main ：Order 仅为数据载体，计算/持久化/邮件由各自服务完成。
 */

#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif
#include "Order.h"
#include "OrderCalculator.h"
#include "DatabaseOrderRepository.h"
#include "SmtpEmailService.h"

using namespace std;

int main() {
#ifdef _WIN32
    // 在 Windows 控制台启用 UTF-8 输出，减少中文输出乱码问题
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    // 创建订单并添加商品（Order 只是数据容器）
    Order order;
    order.addItem("书", 50.0, 2);
    order.addItem("笔", 10.0, 3);

    // 计算总价：由 OrderCalculator 负责，遵循 SRP
    OrderCalculator calc;
    double total = calc.calculateTotal(order);
    cout << "订单商品总价：" << total << endl; // 预期 130

    // 持久化：通过 OrderRepository 抽象实现（这里是 DatabaseOrderRepository）
    DatabaseOrderRepository repo;
    repo.save(order);

    // 发送确认邮件：通过 EmailService 抽象（这里是 SmtpEmailService）
    SmtpEmailService mailer;
    mailer.sendOrderConfirmation(order);

    return 0;
}
