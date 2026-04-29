#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

// 内部状态：可共享字符样式
struct CharacterStyle {
    std::string font;
    int size;
    std::string color;

    std::string key() const {
        return font + "#" + std::to_string(size) + "#" + color;
    }
};

class CharacterFlyweight {
public:
    explicit CharacterFlyweight(CharacterStyle style) : style_(std::move(style)) {}

    void draw(char c, int x, int y) const {
        std::cout << "字符: " << c
                  << "，位置(" << x << "," << y << ")"
                  << "，样式[font=" << style_.font
                  << ", size=" << style_.size
                  << ", color=" << style_.color << "]\n";
    }

private:
    CharacterStyle style_;
};

class CharacterFactory {
public:
    std::shared_ptr<CharacterFlyweight> getFlyweight(const CharacterStyle& style) {
        const auto key = style.key();
        auto it = pool_.find(key);
        if (it != pool_.end()) {
            return it->second;
        }

        auto fly = std::make_shared<CharacterFlyweight>(style);
        pool_[key] = fly;
        return fly;
    }

    std::size_t flyweightCount() const { return pool_.size(); }

private:
    std::unordered_map<std::string, std::shared_ptr<CharacterFlyweight>> pool_;
};

// 外部状态：字符内容与坐标
struct Glyph {
    char ch;
    int x;
    int y;
    std::shared_ptr<CharacterFlyweight> style;

    void draw() const {
        style->draw(ch, x, y);
    }
};

int main() {
    CharacterFactory factory;

    CharacterStyle styleA{"Consolas", 14, "Black"};
    CharacterStyle styleB{"Consolas", 14, "Black"};
    CharacterStyle styleC{"Consolas", 16, "Red"};

    std::vector<Glyph> doc;
    doc.push_back({'H', 0, 0, factory.getFlyweight(styleA)});
    doc.push_back({'E', 1, 0, factory.getFlyweight(styleB)});
    doc.push_back({'L', 2, 0, factory.getFlyweight(styleA)});
    doc.push_back({'L', 3, 0, factory.getFlyweight(styleB)});
    doc.push_back({'O', 4, 0, factory.getFlyweight(styleC)});

    for (const auto& g : doc) {
        g.draw();
    }

    std::cout << "共享样式对象数量: " << factory.flyweightCount() << "\n";
    return 0;
}
