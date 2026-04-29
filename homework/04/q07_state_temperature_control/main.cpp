#include <iostream>
#include <memory>

class TempContext;

class TempState {
public:
    virtual ~TempState() = default;
    virtual void turnOn(TempContext& ctx) = 0;
    virtual void turnOff(TempContext& ctx) = 0;
    virtual void setTarget(TempContext& ctx, double target) = 0;
    virtual const char* name() const = 0;
};

class TempContext {
public:
    TempContext();

    void turnOn() { state_->turnOn(*this); }
    void turnOff() { state_->turnOff(*this); }
    void setTarget(double target) { state_->setTarget(*this, target); }

    void changeState(std::shared_ptr<TempState> state) {
        state_ = std::move(state);
        std::cout << "[状态] 切换为：" << state_->name() << "\n";
    }

    void adjustTo(double target) {
        target_ = target;
        if (current_ < target_) {
            std::cout << "[调节] 当前温度 " << current_ << " < " << target_
                      << "，升温到 " << target_ << "\n";
        } else if (current_ > target_) {
            std::cout << "[调节] 当前温度 " << current_ << " > " << target_
                      << "，降温到 " << target_ << "\n";
        } else {
            std::cout << "[调节] 当前温度已等于目标温度 " << target_ << "\n";
        }
        current_ = target_;
    }

    void setCurrent(double t) { current_ = t; }

private:
    std::shared_ptr<TempState> state_;
    double current_ = 28.0;
    double target_ = 26.0;

    friend class OnState;
    friend class OffState;
};

class OnState : public TempState {
public:
    static std::shared_ptr<TempState> instance() {
        static std::shared_ptr<TempState> inst = std::make_shared<OnState>();
        return inst;
    }

    void turnOn(TempContext&) override {
        std::cout << "[提示] 系统已开启\n";
    }

    void turnOff(TempContext& ctx) override;

    void setTarget(TempContext& ctx, double target) override {
        std::cout << "[开启状态] 接收温度设置指令：" << target << "\n";
        ctx.adjustTo(target);
    }

    const char* name() const override { return "开启"; }
};

class OffState : public TempState {
public:
    static std::shared_ptr<TempState> instance() {
        static std::shared_ptr<TempState> inst = std::make_shared<OffState>();
        return inst;
    }

    void turnOn(TempContext& ctx) override {
        ctx.changeState(OnState::instance());
    }

    void turnOff(TempContext&) override {
        std::cout << "[提示] 系统已关闭\n";
    }

    void setTarget(TempContext&, double) override {
        std::cout << "[关闭状态] 不接受温度设置指令\n";
    }

    const char* name() const override { return "关闭"; }
};

void OnState::turnOff(TempContext& ctx) {
    ctx.changeState(OffState::instance());
}

TempContext::TempContext() : state_(OffState::instance()) {}

int main() {
    TempContext system;

    system.setTarget(24);   // 关闭时不允许
    system.turnOn();
    system.setCurrent(22);
    system.setTarget(25);   // 升温
    system.setCurrent(30);
    system.setTarget(26);   // 降温
    system.turnOff();
    system.setTarget(23);   // 关闭时不允许

    return 0;
}
