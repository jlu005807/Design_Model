# 第2题：线程调度程序（算法 × 操作系统）

## 1. 所选择的设计模式
桥接模式（Bridge）。

说明：把“调度算法”和“操作系统”拆成两个独立变化维度，任意组合，避免类爆炸，并支持未来扩展新算法和新平台。

## 2. 类图
```mermaid
classDiagram
    class OSPlatform {
      <<interface>>
      +runScheduler(name:string) void
    }
    class WindowsPlatform
    class UnixPlatform
    class LinuxPlatform

    class Scheduler {
      <<abstract>>
      -platform:OSPlatform
      +schedule() void
    }
    class TimeSliceScheduler
    class PreemptiveScheduler

    OSPlatform <|.. WindowsPlatform
    OSPlatform <|.. UnixPlatform
    OSPlatform <|.. LinuxPlatform
    Scheduler <|-- TimeSliceScheduler
    Scheduler <|-- PreemptiveScheduler
    Scheduler --> OSPlatform
```

## 3. 核心代码
```cpp
class Scheduler {
public:
    explicit Scheduler(std::shared_ptr<OSPlatform> platform)
        : platform_(std::move(platform)) {}
    virtual void schedule() = 0;
protected:
    std::shared_ptr<OSPlatform> platform_;
};

class TimeSliceScheduler : public Scheduler {
public:
    void schedule() override {
        platform_->runScheduler("时间片");
    }
};
```

完整实现见 `main.cpp`（含中文注释）。
