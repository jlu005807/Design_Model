#include "Shop.h"
#include "Character.h"
#include <algorithm>

using namespace std;

// 商店类实现

// 添加库存
void Shop::addStock(shared_ptr<Item> item) { 
    inventory_.push_back(move(item)); 
}

// 卖出物品给商店
bool Shop::buyFromSeller(const string &itemName, Character &seller) {
  auto item = seller.getBackpack().removeItem(itemName);
  if (!item)
    return false;
  seller.changeGold(item->getPrice());
  inventory_.push_back(item);
  return true;
}

// 买入和卖出物品
bool Shop::sellToBuyer(const string &itemName, Character &buyer) {
    // 查找库存中是否有该物品  
    auto it = find_if(
      inventory_.begin(), inventory_.end(),
      [&](const shared_ptr<Item> &i) { return i->getName() == itemName; });

  // 如果没有找到，返回失败
  if (it == inventory_.end())
    return false;

  // 检查买家是否有足够的金币购买该物品
  int price = (*it)->getPrice();
  // 如果买家金币不足，返回失败
  if (buyer.getGold() < price)
    return false;

  // 买家支付金币并获得物品
  buyer.changeGold(-price);
  buyer.getBackpack().addItem(*it);
  inventory_.erase(it);
  return true;
}
