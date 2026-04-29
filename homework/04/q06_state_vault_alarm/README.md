# 第6题：银行金库报警系统

## 1. 所选择的设计模式
状态模式（State）。

说明：白天/夜晚行为不同，且切换规则固定，使用状态模式可把各时段行为封装到状态类，避免大量 if-else。

## 2. 类图
```mermaid
classDiagram
    class Context {
      <<interface>>
      +changeState(state) void
      +callSecurityCenter(msg) void
      +recordLog(msg) void
    }
    class State {
      <<interface>>
      +doClock(ctx,hour) void
      +doUse(ctx) void
      +doAlarm(ctx) void
      +doPhone(ctx) void
    }
    class DayState
    class NightState
    class VaultSystem

    State <|.. DayState
    State <|.. NightState
    Context <|.. VaultSystem
    VaultSystem --> State
```

## 3. 核心代码
```cpp
void DayState::doUse(Context& ctx) {
    ctx.recordLog("[白天] 金库使用记录");
}

void NightState::doUse(Context& ctx) {
    ctx.callSecurityCenter("[晚上] 夜间使用金库，紧急通知");
}
```

完整实现见 `main.cpp`（含中文注释）。
