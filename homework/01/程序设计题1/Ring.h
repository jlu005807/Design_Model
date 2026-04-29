#pragma once
#include "Item.h"
#include "IEquipable.h"
#include <string>


// 戒指类，表示游戏中的戒指
class Ring : public Item, public IEquipable {
public:
    enum class Stat { Attack, Defense };
    Ring(const std::string& name, Stat s, int bonus, int price);
    ItemType getType() const override;
    int attackBonus() const override;
    int defenseBonus() const override;
private:
    Stat stat_;
    int bonus_;
};
