#include <iostream>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <string>
#include <unordered_map>

class DBConnections {
public:
    // 多例入口：同名连接复用，最多只允许创建 3 个连接对象
    static std::shared_ptr<DBConnections> getInstance(const std::string& name) {
        std::lock_guard<std::mutex> lock(mutex_);

        auto it = instances_.find(name);
        if (it != instances_.end()) {
            return it->second;
        }

        if (instances_.size() >= kMaxInstances) {
            throw std::runtime_error("连接实例已达上限（最多 3 个）");
        }

        auto conn = std::shared_ptr<DBConnections>(new DBConnections(name));
        instances_[name] = conn;
        return conn;
    }

    void connectionInfo() const {
        std::cout << "连接名: " << name_ << "，对象地址: " << this << "\n";
    }

    DBConnections(const DBConnections&) = delete;
    DBConnections& operator=(const DBConnections&) = delete;

private:
    explicit DBConnections(std::string name) : name_(std::move(name)) {}

private:
    static const size_t kMaxInstances = 3;
    static std::unordered_map<std::string, std::shared_ptr<DBConnections>> instances_;
    static std::mutex mutex_;

    std::string name_;
};

std::unordered_map<std::string, std::shared_ptr<DBConnections>> DBConnections::instances_;
std::mutex DBConnections::mutex_;

int main() {
    try {
        auto master = DBConnections::getInstance("master");
        auto slave1 = DBConnections::getInstance("slave1");
        auto slave2 = DBConnections::getInstance("slave2");

        master->connectionInfo();
        slave1->connectionInfo();
        slave2->connectionInfo();

        // 同名复用，不新增实例
        auto masterAgain = DBConnections::getInstance("master");
        masterAgain->connectionInfo();

        // 第 4 个不同名字会触发上限异常
        auto overflow = DBConnections::getInstance("archive");
        overflow->connectionInfo();
    } catch (const std::exception& ex) {
        std::cerr << "错误: " << ex.what() << "\n";
    }

    return 0;
}
