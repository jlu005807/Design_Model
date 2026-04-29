#include <functional>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

void func01() {
    std::cout << "func01()" << std::endl;
}

void func02() {
    std::cout << "func02()" << std::endl;
}

void func03() {
    std::cout << "func03()" << std::endl;
}

// 事件触发器：发布-订阅风格（观察者模式）
class Trigger {
public:
    using Handler = void (*)(void);

    void on(const std::string& eventName, Handler handler) {
        if (handler == nullptr) {
            // 约定：传入空函数指针表示取消该事件所有处理器
            handlers_[eventName].clear();
            return;
        }
        handlers_[eventName].push_back(handler);
    }

    void raiseEvent(const std::string& eventName) {
        auto it = handlers_.find(eventName);
        if (it == handlers_.end()) {
            return;
        }

        // 按题目预期：每个回调分别输出 start/end
        for (auto handler : it->second) {
            std::cout << "Process " << eventName << " start" << std::endl;
            handler();
            std::cout << "Process " << eventName << " end" << std::endl;
        }
    }

private:
    std::unordered_map<std::string, std::vector<Handler>> handlers_;
};

int main() {
    Trigger trigger;

    // 注册事件
    trigger.on("event01", func01);
    trigger.on("event01", func02);
    trigger.on("event02", func02);
    trigger.on("event03", func03);

    // 触发事件
    trigger.raiseEvent("event01");
    trigger.raiseEvent("event02");
    trigger.raiseEvent("event03");

    trigger.on("event01", nullptr);

    trigger.raiseEvent("event01");
    trigger.raiseEvent("event02");

    return 0;
}
