#pragma once
#include <memory>
#include <string>
#include "Backpack.h"
#include "Item.h"

// 人物类，表示游戏中的角色
class Character {
public:
    Character(const std::string& name, int level, int hp, int baseAtk, int baseDef, int gold);

    // 获取背包引用
    Backpack& getBackpack();
    const Backpack& getBackpack() const;

    // 装备和卸下物品
    void equip(const std::string& itemName);
    void unequipWeapon();
    void unequipArmor();
    void unequipRing();

    // 计算总攻击力和总防御力
    int totalAttack() const;
    int totalDefense() const;

    /// 攻击另一个角色
    void attack(Character& target);

    // 获取金币数量
    int getGold() const;

    // 修改金币数量
    void changeGold(int delta);

    // 获取角色名称
    std::string getName() const;
private:

    // 角色属性
    std::string name_;
    int level_;
    int hp_;
    int baseAtk_;
    int baseDef_;
    int gold_;

    // 背包和装备
    std::shared_ptr<Backpack> backpack_;
    std::shared_ptr<Item> equippedWeapon_;
    std::shared_ptr<Item> equippedArmor_;
    std::shared_ptr<Item> equippedRing_;
};
