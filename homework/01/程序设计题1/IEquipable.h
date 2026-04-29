#pragma once

// 可装备接口，表示可以被角色装备的物品
class IEquipable {
public:
    virtual ~IEquipable() = default;
    virtual int attackBonus() const = 0;
    virtual int defenseBonus() const = 0;
};
