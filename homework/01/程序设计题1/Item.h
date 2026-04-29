#pragma once
#include <string>

// 枚举类，表示物品类型
enum class ItemType { Weapon, Armor, Ring, Unknown };

// 基类，表示游戏中的物品
class Item {
public:
    Item(const std::string& name, int price);

    virtual ~Item();

    // 获取物品名称
    std::string getName() const;

    // 获取物品价格
    int getPrice() const;

    // 获取物品类型，纯虚函数，由派生类实现
    virtual ItemType getType() const = 0;

private:
    std::string name_;
    int price_;
};
