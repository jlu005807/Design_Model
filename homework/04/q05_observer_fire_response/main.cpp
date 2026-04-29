#include <iostream>
#include <memory>
#include <vector>

class FireEventObserver {
public:
    virtual ~FireEventObserver() = default;
    virtual void onFireDetected() = 0;
};

class FireDetector {
public:
    void addObserver(std::shared_ptr<FireEventObserver> obs) {
        observers_.push_back(std::move(obs));
    }

    void detectFire() {
        std::cout << "[FireDetector] 检测到火灾异常！\n";
        for (const auto& obs : observers_) {
            obs->onFireDetected();
        }
    }

private:
    std::vector<std::shared_ptr<FireEventObserver>> observers_;
};

class WarningLight : public FireEventObserver {
public:
    void flicker() {
        std::cout << "[WarningLight] 警示灯闪烁\n";
    }

    void onFireDetected() override {
        flicker();
    }
};

class Alarm : public FireEventObserver {
public:
    void alarm() {
        std::cout << "[Alarm] 报警器响起\n";
    }

    void onFireDetected() override {
        alarm();
    }
};

class SecurityDoor : public FireEventObserver {
public:
    void open() {
        std::cout << "[SecurityDoor] 安全逃生门开启\n";
    }

    void onFireDetected() override {
        open();
    }
};

class InsulatedDoor : public FireEventObserver {
public:
    void close() {
        std::cout << "[InsulatedDoor] 隔离门关闭\n";
    }

    void onFireDetected() override {
        close();
    }
};

int main() {
    FireDetector detector;
    detector.addObserver(std::make_shared<WarningLight>());
    detector.addObserver(std::make_shared<Alarm>());
    detector.addObserver(std::make_shared<SecurityDoor>());
    detector.addObserver(std::make_shared<InsulatedDoor>());

    detector.detectFire();
    return 0;
}
