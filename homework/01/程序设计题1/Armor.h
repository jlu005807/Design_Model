#pragma once
#include "Item.h"
#include "IEquipable.h"
#include <string>

// 防具类，表示游戏中的防具
class Armor : public Item, public IEquipable {
public:
    Armor(const std::string& name, int defBonus, int durability, int price);
    ItemType getType() const override;
    int attackBonus() const override;
    int defenseBonus() const override;
private:
    int def_;
    int dur_;
};
