#include <iostream>
#include <memory>
#include <string>
#include <vector>

class ICallObserver {
public:
    virtual ~ICallObserver() = default;
    virtual void onCall(const std::string& roomNo) = 0;
    virtual void onClear(const std::string& roomNo) = 0;
};

class CallCenter {
public:
    void addObserver(std::shared_ptr<ICallObserver> obs) {
        observers_.push_back(std::move(obs));
    }

    // 病房按钮触发呼叫
    void raiseCall(const std::string& roomNo) {
        currentRoom_ = roomNo;
        std::cout << "[系统] 收到病房呼叫：" << roomNo << "\n";
        for (const auto& obs : observers_) {
            obs->onCall(roomNo);
        }
    }

    // 任意显示应答器应答
    void acknowledge() {
        if (currentRoom_.empty()) return;
        std::cout << "[系统] 呼叫已应答：" << currentRoom_ << "\n";
        for (const auto& obs : observers_) {
            obs->onClear(currentRoom_);
        }
        currentRoom_.clear();
    }

private:
    std::string currentRoom_;
    std::vector<std::shared_ptr<ICallObserver>> observers_;
};

class WardDisplay : public ICallObserver {
public:
    WardDisplay(std::string name, std::shared_ptr<CallCenter> center)
        : name_(std::move(name)), center_(std::move(center)) {}

    void onCall(const std::string& roomNo) override {
        std::cout << "[" << name_ << "] 显示病房号：" << roomNo << "\n";
    }

    void onClear(const std::string& roomNo) override {
        std::cout << "[" << name_ << "] 清除病房号：" << roomNo << "\n";
    }

    void pressReplyButton() {
        std::cout << "[" << name_ << "] 按下应答按钮\n";
        center_->acknowledge();
    }

private:
    std::string name_;
    std::shared_ptr<CallCenter> center_;
};

class HallVoiceBroadcaster : public ICallObserver {
public:
    void onCall(const std::string& roomNo) override {
        std::cout << "[大厅语音] 请护理人员前往病房 " << roomNo << "\n";
    }

    void onClear(const std::string&) override {
        std::cout << "[大厅语音] 停止播报\n";
    }
};

int main() {
    auto center = std::make_shared<CallCenter>();

    auto wardDisplay1 = std::make_shared<WardDisplay>("001病房显示器", center);
    auto wardDisplay2 = std::make_shared<WardDisplay>("大厅显示器", center);
    auto broadcaster = std::make_shared<HallVoiceBroadcaster>();

    center->addObserver(wardDisplay1);
    center->addObserver(wardDisplay2);
    center->addObserver(broadcaster);

    center->raiseCall("001");
    wardDisplay2->pressReplyButton();

    return 0;
}
