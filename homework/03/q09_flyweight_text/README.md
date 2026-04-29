# 第9题：文字处理字符共享

## 1. 所选择的设计模式
享元模式（Flyweight）。

说明：将字体/字号/颜色等内部状态共享；坐标和字符内容作为外部状态由客户端传入，从而降低内存占用。

## 2. 类图
```mermaid
classDiagram
    class CharacterStyle {
      +font:string
      +size:int
      +color:string
      +key() string
    }
    class CharacterFlyweight {
      -style:CharacterStyle
      +draw(c:char, x:int, y:int) void
    }
    class CharacterFactory {
      -pool:Map~string,CharacterFlyweight~
      +getFlyweight(style:CharacterStyle) CharacterFlyweight
    }
    class Glyph {
      +ch:char
      +x:int
      +y:int
      +style:CharacterFlyweight
    }

    CharacterFactory --> CharacterFlyweight
    CharacterFlyweight --> CharacterStyle
    Glyph --> CharacterFlyweight
```

## 3. 核心代码
```cpp
class CharacterFactory {
public:
    std::shared_ptr<CharacterFlyweight> getFlyweight(const CharacterStyle& style) {
        auto key = style.key();
        if (pool_.count(key)) return pool_[key];
        pool_[key] = std::make_shared<CharacterFlyweight>(style);
        return pool_[key];
    }
};
```

完整实现见 `main.cpp`（含中文注释）。
