// 程序设计题1：拆分为多文件的客户端入口
#include <iostream>
#include <memory>
#ifdef _WIN32
#include <windows.h>
#endif
#include "Character.h"
#include "Weapon.h"
#include "Armor.h"
#include "Ring.h"
#include "Shop.h"

using namespace std;

int main() {
#ifdef _WIN32
    // 在 Windows 控制台启用 UTF-8 输出，减少中文输出乱码问题
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    // 客户端验证场景
    // 创建两个角色：战士和盗贼
    Character warrior("warrior", 1, 200, 50, 10, 200);
    Character rogue("Rogue", 1, 150, 40, 5, 150);

    // 创建一些物品：武器、盔甲和戒指
    auto sword_war = make_shared<Weapon>("Sword", 30, 100, 80);
    auto sword_rog  = make_shared<Weapon>("Sword", 30, 100, 80);
    auto chainmail  = make_shared<Armor>("Chainmail", 20, 100, 60);
    auto ring_str   = make_shared<Ring>("RingOfStrength", Ring::Stat::Attack, 10, 50);
    auto ring_agi   = make_shared<Ring>("RingOfAgility", Ring::Stat::Defense, 5, 30);

    // 创建商店并添加库存
    Shop shop;
    shop.addStock(ring_agi);

    // 将物品放入角色背包并装备
    warrior.getBackpack().addItem(sword_war);
    warrior.getBackpack().addItem(chainmail);
    rogue.getBackpack().addItem(sword_rog);
    rogue.getBackpack().addItem(ring_str);

    // 装备物品
    warrior.equip("Sword");
    warrior.equip("Chainmail");
    rogue.equip("RingOfStrength");

    // 战士攻击盗贼
    warrior.attack(rogue);

    // 盗贼出售长剑给商店
    bool sold = shop.buyFromSeller("Sword", rogue);
    cout << "盗贼出售长剑：" << (sold?"成功":"失败") << "，当前金币：" << rogue.getGold() << "\n";

    // 盗贼购买敏捷之戒并装备
    bool bought = shop.sellToBuyer("RingOfAgility", rogue);
    cout << "盗贼购买敏捷之戒：" << (bought?"成功":"失败") << "，当前金币：" << rogue.getGold() << "\n";
    rogue.equip("RingOfAgility");

    // 输出战士的总攻击力、盗贼的总防御力和盗贼的剩余金币余额
    cout << "战士的总攻击力：" << warrior.totalAttack() << "\n";
    cout << "盗贼的总防御力：" << rogue.totalDefense() << "\n";
    cout << "盗贼的剩余金币余额：" << rogue.getGold() << "\n";

    return 0;
}
