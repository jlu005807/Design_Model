# 第6题：日志系统创建模块

## 题目描述

**题目描述：**
某软件系统需要支持多种格式的日志记录，如文件日志、数据库日志、网络日志等。

**需求分析：**
- 日志的创建过程较为复杂，需要初始化不同的配置参数（文件路径、数据库连接串、网络地址等）
- 未来可能增加新的日志类型
- 客户端**无需知道具体日志类的名字**
- **增加新日志类型时不需要修改已有代码**（满足开闭原则）

**要求：**
1. 写出所选设计模式的名称
2. 画出类图
3. 给出核心代码

## 1. 所选择的设计模式
工厂方法模式（Factory Method）。

说明：把日志对象创建过程封装到工厂子类中，客户端只依赖抽象 `LoggerFactory` 和 `Logger`，新增日志类型时可扩展不改旧代码。

## 2. 类图
```mermaid
classDiagram
    class Logger {
      <<interface>>
      +log(message:string) void
    }
    class FileLogger
    class DatabaseLogger
    class NetworkLogger
    class LoggerFactory {
      <<interface>>
      +createLogger(config:LoggerConfig) Logger
    }
    class FileLoggerFactory
    class DatabaseLoggerFactory
    class NetworkLoggerFactory

    Logger <|.. FileLogger
    Logger <|.. DatabaseLogger
    Logger <|.. NetworkLogger
    LoggerFactory <|.. FileLoggerFactory
    LoggerFactory <|.. DatabaseLoggerFactory
    LoggerFactory <|.. NetworkLoggerFactory
```

## 3. 核心代码
```cpp
class LoggerFactory {
public:
    virtual ~LoggerFactory() = default;
    virtual std::unique_ptr<Logger> createLogger(const LoggerConfig& config) const = 0;
};

class FileLoggerFactory : public LoggerFactory {
public:
    std::unique_ptr<Logger> createLogger(const LoggerConfig& config) const override {
        return std::make_unique<FileLogger>(config.target);
    }
};
```

完整实现见 `main.cpp`（含中文注释）。
