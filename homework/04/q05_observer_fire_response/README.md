# 第5题：消防应急响应系统

## 1. 所选择的设计模式
观察者模式（Observer）。

说明：`FireDetector` 作为主题，警示灯/报警器/门控设备作为观察者，火灾事件统一广播，响应设备解耦扩展。

## 2. 类图
```mermaid
classDiagram
    class FireDetector {
      +addObserver(obs) void
      +detectFire() void
    }
    class FireEventObserver {
      <<interface>>
      +onFireDetected() void
    }
    class WarningLight
    class Alarm
    class SecurityDoor
    class InsulatedDoor

    FireEventObserver <|.. WarningLight
    FireEventObserver <|.. Alarm
    FireEventObserver <|.. SecurityDoor
    FireEventObserver <|.. InsulatedDoor
    FireDetector --> FireEventObserver
```

## 3. 核心代码
```cpp
void FireDetector::detectFire() {
    for (const auto& obs : observers_) {
        obs->onFireDetected();
    }
}
```

完整实现见 `main.cpp`（含中文注释）。
