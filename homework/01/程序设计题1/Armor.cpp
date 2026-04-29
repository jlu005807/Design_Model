#include "Armor.h"

Armor::Armor(const std::string& name, int defBonus, int durability, int price)
    : Item(name, price), def_(defBonus), dur_(durability) {}

ItemType Armor::getType() const { return ItemType::Armor; }
int Armor::attackBonus() const { return 0; }
int Armor::defenseBonus() const { return def_; }
