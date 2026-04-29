# 第7题：角色创建系统（桥接模式）

## 题目描述

**题目描述：**
某游戏开发团队需要设计一个角色创建系统。

**系统需求：**
- **职业类型**：战士、法师、弓箭手
- **皮肤类型**：默认皮肤、节日皮肤、限定皮肤
- 能够方便地增加新职业或新皮肤
- 客户端可以根据用户选择动态创建具有特定职业和皮肤的角色对象

**约束条件：**
- **避免类爆炸**（不使用多重继承）
- 满足**开闭原则**

**要求：**
1. 写出模式名称
2. 画出类图
3. 给出核心代码

## 1. 所选择的设计模式
桥接模式（Bridge）。

说明：把“职业”与“皮肤”拆成两个可独立扩展的维度，通过组合替代多重继承，避免类爆炸。

## 2. 类图
```mermaid
classDiagram
    class Skin {
      <<interface>>
      +skinName() string
    }
    class DefaultSkin
    class FestivalSkin
    class LimitedSkin
    class Role {
      <<abstract>>
      -skin:Skin
      +show() void
      +roleName() string
      +skill() string
    }
    class Warrior
    class Mage
    class Archer

    Skin <|.. DefaultSkin
    Skin <|.. FestivalSkin
    Skin <|.. LimitedSkin
    Role <|-- Warrior
    Role <|-- Mage
    Role <|-- Archer
    Role --> Skin
```

## 3. 核心代码
```cpp
class Role {
public:
    explicit Role(std::shared_ptr<Skin> skin) : skin_(std::move(skin)) {}
    virtual std::string roleName() const = 0;
    virtual std::string skill() const = 0;
    void show() const {
        std::cout << "角色: " << roleName() << "，皮肤: " << skin_->skinName() << "\n";
    }
protected:
    std::shared_ptr<Skin> skin_;
};
```

完整实现见 `main.cpp`（含中文注释）。
