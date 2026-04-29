#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

class Property {
public:
    explicit Property(std::string id) : id_(std::move(id)) {}
    virtual ~Property() = default;
    virtual std::string type() const = 0;
    std::string id() const { return id_; }

private:
    std::string id_;
};

class Apartment : public Property {
public:
    using Property::Property;
    std::string type() const override { return "公寓"; }
};

class Shop : public Property {
public:
    using Property::Property;
    std::string type() const override { return "商铺"; }
};

class Villa : public Property {
public:
    using Property::Property;
    std::string type() const override { return "别墅"; }
};

// 工厂方法：创建不同物业对象
class PropertyFactory {
public:
    virtual ~PropertyFactory() = default;
    virtual std::unique_ptr<Property> createProperty(const std::string& id) const = 0;
};

class ApartmentFactory : public PropertyFactory {
public:
    std::unique_ptr<Property> createProperty(const std::string& id) const override {
        return std::make_unique<Apartment>(id);
    }
};

class ShopFactory : public PropertyFactory {
public:
    std::unique_ptr<Property> createProperty(const std::string& id) const override {
        return std::make_unique<Shop>(id);
    }
};

class VillaFactory : public PropertyFactory {
public:
    std::unique_ptr<Property> createProperty(const std::string& id) const override {
        return std::make_unique<Villa>(id);
    }
};

class RentalObserver {
public:
    virtual ~RentalObserver() = default;
    virtual void onRented(const std::string& agent,
                          const std::string& type,
                          const std::string& id) = 0;
};

class Supervisor : public RentalObserver {
public:
    void onRented(const std::string& agent,
                  const std::string& type,
                  const std::string& id) override {
        std::cout << "[主管通知] 经纪 " << agent
                  << " 已租出 " << type << "，编号：" << id << "\n";
    }
};

class RentalSystem {
public:
    void addObserver(std::shared_ptr<RentalObserver> observer) {
        observers_.push_back(std::move(observer));
    }

    void rentOut(const std::string& agent, std::unique_ptr<Property> property) {
        std::cout << "[系统] 完成租赁：" << property->type()
                  << "(" << property->id() << ")\n";
        for (const auto& obs : observers_) {
            obs->onRented(agent, property->type(), property->id());
        }
    }

private:
    std::vector<std::shared_ptr<RentalObserver>> observers_;
};

int main() {
    RentalSystem system;
    system.addObserver(std::make_shared<Supervisor>());

    ApartmentFactory apartmentFactory;
    ShopFactory shopFactory;
    VillaFactory villaFactory;

    system.rentOut("张经纪", apartmentFactory.createProperty("APT-101"));
    system.rentOut("李经纪", shopFactory.createProperty("SHP-209"));
    system.rentOut("王经纪", villaFactory.createProperty("VIL-001"));

    return 0;
}
