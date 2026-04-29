#include "Item.h"

Item::Item(const std::string &name, int price) : name_(name), price_(price) {}

Item::~Item() = default;

// 获取物品名称
std::string Item::getName() const { 
    return name_; 
}

// 获取物品价格
int Item::getPrice() const { 
    return price_; 
}
