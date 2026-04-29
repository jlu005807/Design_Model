#include "Backpack.h"
#include <algorithm>
#include <iostream>

using namespace std;

// 背包类实现
void Backpack::addItem(shared_ptr<Item> item) { items_.push_back(move(item)); }

// 从背包中移除物品，返回该物品的智能指针，如果没有找到则返回 nullptr
shared_ptr<Item> Backpack::removeItem(const string& name) {
    auto it = find_if(items_.begin(), items_.end(), [&](const shared_ptr<Item>& i){ return i->getName()==name; });
    if(it==items_.end()) return nullptr;
    auto res = *it; items_.erase(it); return res;
}

// 在背包中查找物品，返回该物品的智能指针，如果没有找到则返回 nullptr
shared_ptr<Item> Backpack::findItem(const string& name) const {
    auto it = find_if(items_.begin(), items_.end(), [&](const shared_ptr<Item>& i){ return i->getName()==name; });
    if(it==items_.end()) return nullptr; return *it;
}

// 列出背包中的所有物品
void Backpack::listItems() const {
    for(auto &p: items_) cout << "  - " << p->getName() << " (" << p->getPrice() << ")\n";
}
