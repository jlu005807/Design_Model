# 第7题：温度自动调节系统

## 1. 所选择的设计模式
状态模式（State）。

说明：系统开启/关闭时可接收指令集合不同，且行为不同，使用状态模式可将状态相关逻辑内聚到状态类。

## 2. 类图
```mermaid
classDiagram
    class TempState {
      <<interface>>
      +turnOn(ctx) void
      +turnOff(ctx) void
      +setTarget(ctx,target) void
    }
    class OnState
    class OffState
    class TempContext {
      +turnOn() void
      +turnOff() void
      +setTarget(target) void
      +adjustTo(target) void
    }

    TempState <|.. OnState
    TempState <|.. OffState
    TempContext --> TempState
```

## 3. 核心代码
```cpp
void OffState::setTarget(TempContext&, double) {
    std::cout << "[关闭状态] 不接受温度设置指令\n";
}

void OnState::setTarget(TempContext& ctx, double target) {
    ctx.adjustTo(target);
}
```

完整实现见 `main.cpp`（含中文注释）。
