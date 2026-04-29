#include <iostream>
#include <memory>
#include <string>

// 实现维度：操作系统平台
class OSPlatform {
public:
    virtual ~OSPlatform() = default;
    virtual void runScheduler(const std::string& schedulerName) = 0;
};

class WindowsPlatform : public OSPlatform {
public:
    void runScheduler(const std::string& schedulerName) override {
        std::cout << "[Windows] 执行 " << schedulerName << " 调度\n";
    }
};

class UnixPlatform : public OSPlatform {
public:
    void runScheduler(const std::string& schedulerName) override {
        std::cout << "[Unix] 执行 " << schedulerName << " 调度\n";
    }
};

class LinuxPlatform : public OSPlatform {
public:
    void runScheduler(const std::string& schedulerName) override {
        std::cout << "[Linux] 执行 " << schedulerName << " 调度\n";
    }
};

// 抽象维度：调度算法
class Scheduler {
public:
    explicit Scheduler(std::shared_ptr<OSPlatform> platform) : platform_(std::move(platform)) {}
    virtual ~Scheduler() = default;
    virtual void schedule() = 0;

protected:
    std::shared_ptr<OSPlatform> platform_;
};

class TimeSliceScheduler : public Scheduler {
public:
    explicit TimeSliceScheduler(std::shared_ptr<OSPlatform> platform)
        : Scheduler(std::move(platform)) {}

    void schedule() override {
        platform_->runScheduler("时间片");
    }
};

class PreemptiveScheduler : public Scheduler {
public:
    explicit PreemptiveScheduler(std::shared_ptr<OSPlatform> platform)
        : Scheduler(std::move(platform)) {}

    void schedule() override {
        platform_->runScheduler("抢占式");
    }
};

int main() {
    auto win = std::make_shared<WindowsPlatform>();
    auto unix = std::make_shared<UnixPlatform>();
    auto linux = std::make_shared<LinuxPlatform>();

    TimeSliceScheduler s1(win);
    PreemptiveScheduler s2(unix);
    TimeSliceScheduler s3(linux);

    s1.schedule();
    s2.schedule();
    s3.schedule();

    return 0;
}
