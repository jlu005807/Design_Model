# 第1题：视频监控系统播放器兼容

## 1. 所选择的设计模式
适配器模式（Adapter）。

说明：系统对外只暴露统一接口 `IMediaPlayer`，通过适配器兼容 Windows Media Player 与 Real Player 的不同 API，并且可无侵入扩展新播放器。

## 2. 类图
```mermaid
classDiagram
    class IMediaPlayer {
      <<interface>>
      +play(filePath:string) void
    }
    class WindowsMediaPlayerAPI {
      +playWMV(filePath:string) void
    }
    class RealPlayerAPI {
      +openRM(filePath:string) void
    }
    class WindowsMediaPlayerAdapter
    class RealPlayerAdapter

    IMediaPlayer <|.. WindowsMediaPlayerAdapter
    IMediaPlayer <|.. RealPlayerAdapter
    WindowsMediaPlayerAdapter --> WindowsMediaPlayerAPI
    RealPlayerAdapter --> RealPlayerAPI
```

## 3. 核心代码
```cpp
class IMediaPlayer {
public:
    virtual ~IMediaPlayer() = default;
    virtual void play(const std::string& filePath) = 0;
};

class RealPlayerAdapter : public IMediaPlayer {
public:
    void play(const std::string& filePath) override {
        player_->openRM(filePath);
    }
private:
    std::unique_ptr<RealPlayerAPI> player_;
};
```

完整实现见 `main.cpp`（含中文注释）。
