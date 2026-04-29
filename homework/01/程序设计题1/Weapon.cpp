#include "Weapon.h"

Weapon::Weapon(const std::string& name, int atkBonus, int durability, int price)
    : Item(name, price), atk_(atkBonus), dur_(durability) {}

    // 实现纯虚函数，返回物品类型，武器的类型是 ItemType::Weapon
ItemType Weapon::getType() const { return ItemType::Weapon; }


int Weapon::attackBonus() const { return atk_; }
int Weapon::defenseBonus() const { return 0; }
