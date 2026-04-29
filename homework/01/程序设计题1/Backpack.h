#pragma once
#include <vector>
#include <memory>
#include <string>
#include "Item.h"


// 背包类，表示角色的背包，可以存放多个物品
class Backpack {
public:
    void addItem(std::shared_ptr<Item> item);
    std::shared_ptr<Item> removeItem(const std::string& name);
    std::shared_ptr<Item> findItem(const std::string& name) const;
    void listItems() const;
private:
    std::vector<std::shared_ptr<Item>> items_;
};
