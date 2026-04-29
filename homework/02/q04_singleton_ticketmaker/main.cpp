#include <iostream>
#include <mutex>

// 单例：全局只能有一个 TicketMaker 实例
class TicketMaker {
public:
    static TicketMaker& instance() {
        // C++11 起，局部静态变量初始化线程安全
        static TicketMaker instance;
        return instance;
    }

    int getNextTicketNumber() {
        // 加锁保证并发下编号递增正确
        /**
         * @brief 使用 RAII 机制自动管理互斥锁
         *
         * std::lock_guard 是一个作用域锁（scope lock），采用 RAII（资源获取即初始化）模式：
         * - 构造时自动锁定 mutex_
         * - 作用域结束时自动解锁（通过析构函数）
         * - 确保即使发生异常，互斥锁也能被正确释放，防止死锁
         *
         * 此代码通常用于保护共享资源的线程安全访问，
         * 保证同一时刻只有一个线程能够进入临界区
         */
        std::lock_guard<std::mutex> lock(mutex_);
        return nextTicket_++;
    }

    TicketMaker(const TicketMaker&) = delete;
    TicketMaker& operator=(const TicketMaker&) = delete;

private:
    TicketMaker() : nextTicket_(1000) {}

private:
    int nextTicket_;
    std::mutex mutex_;
};

int main() {
    TicketMaker& maker1 = TicketMaker::instance();
    TicketMaker& maker2 = TicketMaker::instance();

    std::cout << "maker1 地址: " << &maker1 << "\n";
    std::cout << "maker2 地址: " << &maker2 << "\n";
    std::cout << "下一个票号: " << maker1.getNextTicketNumber() << "\n";
    std::cout << "下一个票号: " << maker2.getNextTicketNumber() << "\n";
    std::cout << "下一个票号: " << maker1.getNextTicketNumber() << "\n";

    return 0;
}
