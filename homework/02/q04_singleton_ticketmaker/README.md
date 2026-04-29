# 第4题：单例模式改造（TicketMaker）

## 题目描述

**题目描述：**
在下面的 `TicketMaker` 类中，每次调用 `getNextTicketNumber` 方法都会返回 1000, 1001, 1002… 的数列。可以用它生成票的编号或是其他序列号。

**问题：**
在现在该类的实现方式下，可以生成多个该类的实例。

**要求：**
修改代码，**确保只能生成一个该类的实例**（实现单例模式）。

## 1. 所选择的设计模式
单例模式（Singleton）。

说明：限制 `TicketMaker` 只能创建一个实例，所有票号发放都从同一对象出发，保证序列号唯一且连续。

## 2. 类图
```mermaid
classDiagram
    class TicketMaker {
      -nextTicket:int
      -mutex:mutex
      -TicketMaker()
      +instance() TicketMaker&
      +getNextTicketNumber() int
    }
```

## 3. 核心代码
```cpp
class TicketMaker {
public:
    static TicketMaker& instance() {
        static TicketMaker instance;
        return instance;
    }

    int getNextTicketNumber() {
        std::lock_guard<std::mutex> lock(mutex_);
        return nextTicket_++;
    }

private:
    TicketMaker() : nextTicket_(1000) {}
};
```

完整实现见 `main.cpp`（含中文注释）。
