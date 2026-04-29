#include "Character.h"
#include "IEquipable.h"
#include <iostream>
#include <memory>

using namespace std;

Character::Character(const std::string& name, int level, int hp, int baseAtk, int baseDef, int gold)
    : name_(name), level_(level), hp_(hp), baseAtk_(baseAtk), baseDef_(baseDef), gold_(gold), backpack_(make_shared<Backpack>()) {}

Backpack& Character::getBackpack() { return *backpack_; }
const Backpack& Character::getBackpack() const { return *backpack_; }

// 装备物品
void Character::equip(const string& itemName) {
    auto item = backpack_->findItem(itemName);
    if(!item) { cout << name_ << " 背包里没有 " << itemName << "\n"; return; }
    if(item->getType()==ItemType::Weapon) equippedWeapon_ = item;
    else if(item->getType()==ItemType::Armor) equippedArmor_ = item;
    else if(item->getType()==ItemType::Ring) equippedRing_ = item;
}


// 卸下装备
void Character::unequipWeapon() { equippedWeapon_.reset(); }
void Character::unequipArmor() { equippedArmor_.reset(); }
void Character::unequipRing() { equippedRing_.reset(); }

// 计算总攻击力
int Character::totalAttack() const {
    int total = baseAtk_;
    if(equippedWeapon_) {
        auto p = dynamic_pointer_cast<IEquipable>(equippedWeapon_);
        if(p) total += p->attackBonus();
    }
    if(equippedRing_) {
        auto p = dynamic_pointer_cast<IEquipable>(equippedRing_);
        if(p) total += p->attackBonus();
    }
    return total;
}

// 计算总防御力
int Character::totalDefense() const {
    int total = baseDef_;
    if(equippedArmor_) {
        auto p = dynamic_pointer_cast<IEquipable>(equippedArmor_);
        if(p) total += p->defenseBonus();
    }
    if(equippedRing_) {
        auto p = dynamic_pointer_cast<IEquipable>(equippedRing_);
        if(p) total += p->defenseBonus();
    }
    return total;
}

// 攻击另一个角色
void Character::attack(Character& target) {
    int dmg = max(totalAttack() - target.totalDefense(), 1);
    target.hp_ -= dmg;
    cout << name_ << " 攻击了 " << target.name_ << "，造成伤害 " << dmg << "。\n";
}
 
// 获取金币数量，修改金币数量，获取角色名称
int Character::getGold() const { return gold_; }
void Character::changeGold(int delta) { gold_ += delta; }
string Character::getName() const { return name_; }
