# 第10题：事件循环处理模型与回调函数设计

## 1. 所选择的设计模式
观察者模式（Observer / 发布-订阅）。

说明：`Trigger` 作为事件主题，回调函数作为观察者，支持一个事件绑定多个回调、触发时按注册顺序执行、并支持清空指定事件的回调集合。

## 2. 类图
```mermaid
classDiagram
    class Trigger {
      -handlers:Map~string,vector~Handler~~
      +on(eventName:string, handler:Handler) void
      +raiseEvent(eventName:string) void
    }

    class Handler {
      <<function>>
      +operator()() void
    }

    Trigger --> Handler
```

## 3. 核心代码
```cpp
void Trigger::on(const std::string& eventName, Handler handler) {
    if (handler == nullptr) {
        handlers_[eventName].clear();
        return;
    }
    handlers_[eventName].push_back(handler);
}

void Trigger::raiseEvent(const std::string& eventName) {
    for (auto handler : handlers_[eventName]) {
        std::cout << "Process " << eventName << " start" << std::endl;
        handler();
        std::cout << "Process " << eventName << " end" << std::endl;
    }
}
```

完整实现见 `main.cpp`（含中文注释）。
