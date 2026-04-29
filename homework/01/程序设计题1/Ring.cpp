#include "Ring.h"

Ring::Ring(const std::string &name, Stat s, int bonus, int price)
    : Item(name, price), stat_(s), bonus_(bonus) {}

ItemType Ring::getType() const { return ItemType::Ring; }
int Ring::attackBonus() const { return stat_ == Stat::Attack ? bonus_ : 0; }
int Ring::defenseBonus() const { return stat_ == Stat::Defense ? bonus_ : 0; }
