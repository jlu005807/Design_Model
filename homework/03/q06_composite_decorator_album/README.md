# 第6题：电子相册自动生成系统

## 1. 所选择的设计模式
组合模式（Composite） + 装饰器模式（Decorator）。

说明：
- 组合模式用于年/月/日目录树和照片叶子节点统一管理。
- 装饰器模式用于给照片动态叠加音效、花边等特效。

## 2. 类图
```mermaid
classDiagram
    class AlbumComponent {
      <<interface>>
      +add(component) void
      +print(depth:int) void
    }
    class AlbumFolder
    class PhotoLeaf

    class PhotoContent {
      <<interface>>
      +render() string
    }
    class BasePhoto
    class PhotoEffectDecorator
    class SoundEffect
    class FrameEffect

    AlbumComponent <|-- AlbumFolder
    AlbumComponent <|-- PhotoLeaf
    PhotoLeaf --> PhotoContent

    PhotoContent <|.. BasePhoto
    PhotoContent <|-- PhotoEffectDecorator
    PhotoEffectDecorator <|-- SoundEffect
    PhotoEffectDecorator <|-- FrameEffect
    PhotoEffectDecorator --> PhotoContent
```

## 3. 核心代码
```cpp
std::shared_ptr<PhotoContent> p1 = std::make_shared<BasePhoto>("IMG_0001.jpg");
p1 = std::make_shared<SoundEffect>(p1);
p1 = std::make_shared<FrameEffect>(p1);

class AlbumFolder : public AlbumComponent {
public:
    void add(std::shared_ptr<AlbumComponent> child) override {
        children_.push_back(std::move(child));
    }
};
```

完整实现见 `main.cpp`（含中文注释）。
