#include <iostream>
#include <memory>
#include <string>
#include <vector>

// -------------------- 照片特效（装饰器） --------------------
class PhotoContent {
public:
    virtual ~PhotoContent() = default;
    virtual std::string render() const = 0;
};

class BasePhoto : public PhotoContent {
public:
    explicit BasePhoto(std::string fileName) : fileName_(std::move(fileName)) {}

    std::string render() const override {
        return "照片(" + fileName_ + ")";
    }

private:
    std::string fileName_;
};

class PhotoEffectDecorator : public PhotoContent {
public:
    explicit PhotoEffectDecorator(std::shared_ptr<PhotoContent> inner)
        : inner_(std::move(inner)) {}

protected:
    std::shared_ptr<PhotoContent> inner_;
};

class SoundEffect : public PhotoEffectDecorator {
public:
    using PhotoEffectDecorator::PhotoEffectDecorator;

    std::string render() const override {
        return inner_->render() + " + 音效";
    }
};

class FrameEffect : public PhotoEffectDecorator {
public:
    using PhotoEffectDecorator::PhotoEffectDecorator;

    std::string render() const override {
        return inner_->render() + " + 花边";
    }
};

// -------------------- 相册目录（组合模式） --------------------
class AlbumComponent {
public:
    virtual ~AlbumComponent() = default;
    virtual void add(std::shared_ptr<AlbumComponent>) {}
    virtual void print(int depth = 0) const = 0;
};

class AlbumFolder : public AlbumComponent {
public:
    explicit AlbumFolder(std::string name) : name_(std::move(name)) {}

    void add(std::shared_ptr<AlbumComponent> child) override {
        children_.push_back(std::move(child));
    }

    void print(int depth = 0) const override {
        std::cout << std::string(depth * 2, ' ') << "[目录] " << name_ << "\n";
        for (const auto& child : children_) {
            child->print(depth + 1);
        }
    }

private:
    std::string name_;
    std::vector<std::shared_ptr<AlbumComponent>> children_;
};

class PhotoLeaf : public AlbumComponent {
public:
    explicit PhotoLeaf(std::shared_ptr<PhotoContent> photo) : photo_(std::move(photo)) {}

    void print(int depth = 0) const override {
        std::cout << std::string(depth * 2, ' ') << "- " << photo_->render() << "\n";
    }

private:
    std::shared_ptr<PhotoContent> photo_;
};

int main() {
    auto year = std::make_shared<AlbumFolder>("2026年");
    auto month = std::make_shared<AlbumFolder>("04月");
    auto day = std::make_shared<AlbumFolder>("18日");

    std::shared_ptr<PhotoContent> p1 = std::make_shared<BasePhoto>("IMG_0001.jpg");
    p1 = std::make_shared<SoundEffect>(p1);
    p1 = std::make_shared<FrameEffect>(p1);

    day->add(std::make_shared<PhotoLeaf>(p1));
    month->add(day);
    year->add(month);

    year->print();
    return 0;
}
