# 第3题：病房呼叫应答仿真系统

## 1. 所选择的设计模式
观察者模式（Observer）。

说明：呼叫中心作为主题，显示应答器与大厅播报器作为观察者。呼叫与清除事件统一广播，任意应答器都可触发“停止显示/停止播报”。

## 2. 类图
```mermaid
classDiagram
    class ICallObserver {
      <<interface>>
      +onCall(roomNo:string) void
      +onClear(roomNo:string) void
    }
    class CallCenter {
      +addObserver(obs) void
      +raiseCall(roomNo:string) void
      +acknowledge() void
    }
    class WardDisplay
    class HallVoiceBroadcaster

    ICallObserver <|.. WardDisplay
    ICallObserver <|.. HallVoiceBroadcaster
    CallCenter --> ICallObserver
    WardDisplay --> CallCenter
```

## 3. 核心代码
```cpp
void CallCenter::raiseCall(const std::string& roomNo) {
    for (const auto& obs : observers_) {
        obs->onCall(roomNo);
    }
}

void CallCenter::acknowledge() {
    for (const auto& obs : observers_) {
        obs->onClear(currentRoom_);
    }
}
```

完整实现见 `main.cpp`（含中文注释）。
