#pragma once
#include <vector>
#include <memory>
#include <string>
#include "Item.h"

class Character; // forward

// 商店类，表示游戏中的商店
class Shop {
public:
    // 添加库存
    void addStock(std::shared_ptr<Item> item);
    // 买入和卖出物品
    bool sellToBuyer(const std::string& itemName, Character& buyer);
    // 卖出物品给商店
    bool buyFromSeller(const std::string& itemName, Character& seller);
private:
    std::vector<std::shared_ptr<Item>> inventory_;
};
