# 第4题：物业租赁管理系统

## 1. 所选择的设计模式
工厂方法模式（Factory Method） + 观察者模式（Observer）。

说明：
- 工厂方法用于扩展物业类型（公寓、商铺、别墅等）。
- 观察者模式用于经纪租出物业后自动通知主管。

## 2. 类图
```mermaid
classDiagram
    class Property {
      <<abstract>>
      +type() string
      +id() string
    }
    class Apartment
    class Shop
    class Villa

    class PropertyFactory {
      <<interface>>
      +createProperty(id:string) Property
    }
    class ApartmentFactory
    class ShopFactory
    class VillaFactory

    class RentalSystem {
      +rentOut(agent, property) void
      +addObserver(observer) void
    }
    class RentalObserver {
      <<interface>>
      +onRented(agent,type,id) void
    }
    class Supervisor

    Property <|-- Apartment
    Property <|-- Shop
    Property <|-- Villa

    PropertyFactory <|.. ApartmentFactory
    PropertyFactory <|.. ShopFactory
    PropertyFactory <|.. VillaFactory

    RentalObserver <|.. Supervisor
    RentalSystem --> RentalObserver
```

## 3. 核心代码
```cpp
class PropertyFactory {
public:
    virtual std::unique_ptr<Property> createProperty(const std::string& id) const = 0;
};

void RentalSystem::rentOut(const std::string& agent, std::unique_ptr<Property> property) {
    for (const auto& obs : observers_) {
        obs->onRented(agent, property->type(), property->id());
    }
}
```

完整实现见 `main.cpp`（含中文注释）。
