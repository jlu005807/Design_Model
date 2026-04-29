#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>

struct LoggerConfig {
    std::string target;  // 文件路径 / 连接串 / 网络地址
};

class Logger {
public:
    virtual ~Logger() = default;
    virtual void log(const std::string& message) = 0;
};

class FileLogger : public Logger {
public:
    explicit FileLogger(std::string filePath) : filePath_(std::move(filePath)) {}

    void log(const std::string& message) override {
        std::cout << "[文件日志] path=" << filePath_ << " message=" << message << "\n";
    }

private:
    std::string filePath_;
};

class DatabaseLogger : public Logger {
public:
    explicit DatabaseLogger(std::string conn) : connStr_(std::move(conn)) {}

    void log(const std::string& message) override {
        std::cout << "[数据库日志] conn=" << connStr_ << " message=" << message << "\n";
    }

private:
    std::string connStr_;
};

class NetworkLogger : public Logger {
public:
    explicit NetworkLogger(std::string endpoint) : endpoint_(std::move(endpoint)) {}

    void log(const std::string& message) override {
        std::cout << "[网络日志] endpoint=" << endpoint_ << " message=" << message << "\n";
    }

private:
    std::string endpoint_;
};

// 工厂方法抽象：将“创建具体日志对象”的职责延迟到子类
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

class DatabaseLoggerFactory : public LoggerFactory {
public:
    std::unique_ptr<Logger> createLogger(const LoggerConfig& config) const override {
        return std::make_unique<DatabaseLogger>(config.target);
    }
};

class NetworkLoggerFactory : public LoggerFactory {
public:
    std::unique_ptr<Logger> createLogger(const LoggerConfig& config) const override {
        return std::make_unique<NetworkLogger>(config.target);
    }
};

class LoggerFactoryRegistry {
public:
    void registerFactory(const std::string& type, std::unique_ptr<LoggerFactory> factory) {
        factories_[type] = std::move(factory);
    }

    std::unique_ptr<Logger> createLogger(const std::string& type, const LoggerConfig& config) const {
        auto it = factories_.find(type);
        if (it == factories_.end()) {
            throw std::invalid_argument("未注册的日志类型: " + type);
        }
        return it->second->createLogger(config);
    }

private:
    std::unordered_map<std::string, std::unique_ptr<LoggerFactory>> factories_;
};

int main() {
    LoggerFactoryRegistry registry;
    registry.registerFactory("file", std::make_unique<FileLoggerFactory>());
    registry.registerFactory("db", std::make_unique<DatabaseLoggerFactory>());
    registry.registerFactory("net", std::make_unique<NetworkLoggerFactory>());

    try {
        auto fileLogger = registry.createLogger("file", LoggerConfig{"./logs/app.log"});
        auto dbLogger = registry.createLogger("db", LoggerConfig{"Server=127.0.0.1;DB=LogCenter"});
        auto netLogger = registry.createLogger("net", LoggerConfig{"udp://10.0.0.8:9090"});

        fileLogger->log("用户登录成功");
        dbLogger->log("订单创建成功");
        netLogger->log("服务健康检查通过");
    } catch (const std::exception& ex) {
        std::cerr << "错误: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
