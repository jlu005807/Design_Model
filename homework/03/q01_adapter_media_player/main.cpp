#include <iostream>
#include <memory>
#include <string>
#include <vector>

// 目标接口：系统内部统一使用的播放器接口
class IMediaPlayer {
public:
    virtual ~IMediaPlayer() = default;
    virtual void play(const std::string& filePath) = 0;
};

// 被适配者1：Windows Media Player 的旧接口
class WindowsMediaPlayerAPI {
public:
    void playWMV(const std::string& filePath) {
        std::cout << "[WindowsMediaPlayer] 播放文件: " << filePath << "\n";
    }
};

// 被适配者2：Real Player 的旧接口
class RealPlayerAPI {
public:
    void openRM(const std::string& filePath) {
        std::cout << "[RealPlayer] 播放文件: " << filePath << "\n";
    }
};

// 适配器：将 WindowsMediaPlayerAPI 适配到统一接口
class WindowsMediaPlayerAdapter : public IMediaPlayer {
public:
    WindowsMediaPlayerAdapter() : player_(std::make_unique<WindowsMediaPlayerAPI>()) {}

    void play(const std::string& filePath) override {
        player_->playWMV(filePath);
    }

private:
    std::unique_ptr<WindowsMediaPlayerAPI> player_;
};

// 适配器：将 RealPlayerAPI 适配到统一接口
class RealPlayerAdapter : public IMediaPlayer {
public:
    RealPlayerAdapter() : player_(std::make_unique<RealPlayerAPI>()) {}

    void play(const std::string& filePath) override {
        player_->openRM(filePath);
    }

private:
    std::unique_ptr<RealPlayerAPI> player_;
};

int main() {
    std::vector<std::unique_ptr<IMediaPlayer>> players;
    players.push_back(std::make_unique<WindowsMediaPlayerAdapter>());
    players.push_back(std::make_unique<RealPlayerAdapter>());

    players[0]->play("monitor_20260418.wmv");
    players[1]->play("monitor_20260418.rm");

    return 0;
}
