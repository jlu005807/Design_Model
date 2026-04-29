#include <iostream>
#include <memory>
#include <string>

class Context;

class State {
public:
    virtual ~State() = default;
    virtual void doClock(Context& ctx, int hour) = 0;
    virtual void doUse(Context& ctx) = 0;
    virtual void doAlarm(Context& ctx) = 0;
    virtual void doPhone(Context& ctx) = 0;
    virtual std::string name() const = 0;
};

class Context {
public:
    virtual ~Context() = default;
    virtual void changeState(std::shared_ptr<State> state) = 0;
    virtual void callSecurityCenter(const std::string& msg) = 0;
    virtual void recordLog(const std::string& msg) = 0;
};

class DayState : public State {
public:
    static std::shared_ptr<State> instance() {
        static std::shared_ptr<State> inst = std::make_shared<DayState>();
        return inst;
    }

    void doClock(Context& ctx, int hour) override;
    void doUse(Context& ctx) override {
        ctx.recordLog("[白天] 金库使用记录");
    }
    void doAlarm(Context& ctx) override {
        ctx.callSecurityCenter("[白天] 按下警铃，紧急通知");
    }
    void doPhone(Context& ctx) override {
        ctx.callSecurityCenter("[白天] 正常呼叫警报中心");
    }
    std::string name() const override { return "白天状态"; }
};

class NightState : public State {
public:
    static std::shared_ptr<State> instance() {
        static std::shared_ptr<State> inst = std::make_shared<NightState>();
        return inst;
    }

    void doClock(Context& ctx, int hour) override;
    void doUse(Context& ctx) override {
        ctx.callSecurityCenter("[晚上] 夜间使用金库，紧急通知");
    }
    void doAlarm(Context& ctx) override {
        ctx.callSecurityCenter("[晚上] 按下警铃，紧急通知");
    }
    void doPhone(Context& ctx) override {
        ctx.recordLog("[晚上] 留言电话，已记录");
    }
    std::string name() const override { return "夜晚状态"; }
};

class VaultSystem : public Context {
public:
    VaultSystem() : state_(DayState::instance()) {}

    void setClock(int hour) {
        std::cout << "\n[时钟] 当前时间：" << hour << ":00\n";
        state_->doClock(*this, hour);
    }

    void useSafe() {
        std::cout << "[动作] 使用金库\n";
        state_->doUse(*this);
    }

    void pressAlarm() {
        std::cout << "[动作] 按下警铃\n";
        state_->doAlarm(*this);
    }

    void callPhone() {
        std::cout << "[动作] 使用电话\n";
        state_->doPhone(*this);
    }

    void changeState(std::shared_ptr<State> state) override {
        if (state_->name() != state->name()) {
            std::cout << "[状态切换] " << state_->name() << " -> " << state->name() << "\n";
            state_ = std::move(state);
        }
    }

    void callSecurityCenter(const std::string& msg) override {
        std::cout << "[警报中心] " << msg << "\n";
    }

    void recordLog(const std::string& msg) override {
        std::cout << "[日志] " << msg << "\n";
    }

private:
    std::shared_ptr<State> state_;
};

void DayState::doClock(Context& ctx, int hour) {
    if (hour < 9 || hour >= 17) {
        ctx.changeState(NightState::instance());
    }
}

void NightState::doClock(Context& ctx, int hour) {
    if (hour >= 9 && hour < 17) {
        ctx.changeState(DayState::instance());
    }
}

int main() {
    VaultSystem system;

    system.setClock(10);
    system.useSafe();
    system.callPhone();

    system.setClock(20);
    system.useSafe();
    system.callPhone();
    system.pressAlarm();

    return 0;
}
