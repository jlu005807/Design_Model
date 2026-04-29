# 第5题：多例模式实现（DBConnections）

## 题目描述

**题目描述：**
请按照单例模式的思想，重新实现下面给出的 `DBConnections` 类。

**原代码：**
```cpp
class DBConnections {
public:
    DBConnections() { ... }
    ~DBConnections() { ... }
    void ConnectionInfo() { ... }
};
```

**要求：**
确保系统中该类的实例对象**最多只能存在三个**（实现有上限的多例模式/Multiton）。

## 1. 所选择的设计模式
多例模式（Multiton，带上限）。

说明：按连接名复用实例，并限制总实例数最多 3 个，兼顾“复用”和“数量控制”。

## 2. 类图
```mermaid
classDiagram
    class DBConnections {
      -name:string
      -instances:Map~string,DBConnections~
      -kMaxInstances:size_t=3
      -DBConnections(name:string)
      +getInstance(name:string) shared_ptr~DBConnections~
      +connectionInfo() void
    }
```

## 3. 核心代码
```cpp
class DBConnections {
public:
    static std::shared_ptr<DBConnections> getInstance(const std::string& name) {
        auto it = instances_.find(name);
        if (it != instances_.end()) return it->second;
        if (instances_.size() >= kMaxInstances) throw std::runtime_error("最多 3 个实例");
        auto conn = std::shared_ptr<DBConnections>(new DBConnections(name));
        instances_[name] = conn;
        return conn;
    }
private:
    explicit DBConnections(std::string name) : name_(std::move(name)) {}
};
```

完整实现见 `main.cpp`（含中文注释）。
