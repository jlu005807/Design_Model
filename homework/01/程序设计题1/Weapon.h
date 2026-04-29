#pragma once
#include "Item.h"
#include "IEquipable.h"
#include <string>


// 武器类，表示游戏中的武器
class Weapon : public Item, public IEquipable {
public:
    Weapon(const std::string& name, int atkBonus, int durability, int price);
    ItemType getType() const override; // 实现纯虚函数，返回物品类型
    int attackBonus() const override; // 实现攻击力加成
    int defenseBonus() const override; // 实现防御力加成，武器通常没有防御加成，返回0
private:
// 武器属性：攻击加成和耐久度
    int atk_;
    int dur_;
};
