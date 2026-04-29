#include <iostream>
#include <memory>
#include <string>

// 实现层接口：皮肤维度
class Skin {
public:
    virtual ~Skin() = default;
    virtual std::string skinName() const = 0;
};

class DefaultSkin : public Skin {
public:
    std::string skinName() const override { return "默认皮肤"; }
};

class FestivalSkin : public Skin {
public:
    std::string skinName() const override { return "节日皮肤"; }
};

class LimitedSkin : public Skin {
public:
    std::string skinName() const override { return "限定皮肤"; }
};

// 抽象层：职业维度
class Role {
public:
    explicit Role(std::shared_ptr<Skin> skin) : skin_(std::move(skin)) {}
    virtual ~Role() = default;

    virtual std::string roleName() const = 0;
    virtual std::string skill() const = 0;

    void show() const {
        std::cout << "角色: " << roleName()
                  << "，皮肤: " << skin_->skinName()
                  << "，技能: " << skill() << "\n";
    }

protected:
    std::shared_ptr<Skin> skin_;
};

class Warrior : public Role {
public:
    explicit Warrior(std::shared_ptr<Skin> skin) : Role(std::move(skin)) {}
    std::string roleName() const override { return "战士"; }
    std::string skill() const override { return "旋风斩"; }
};

class Mage : public Role {
public:
    explicit Mage(std::shared_ptr<Skin> skin) : Role(std::move(skin)) {}
    std::string roleName() const override { return "法师"; }
    std::string skill() const override { return "火球术"; }
};

class Archer : public Role {
public:
    explicit Archer(std::shared_ptr<Skin> skin) : Role(std::move(skin)) {}
    std::string roleName() const override { return "弓箭手"; }
    std::string skill() const override { return "多重箭"; }
};

int main() {
    auto defaultSkin = std::make_shared<DefaultSkin>();
    auto festivalSkin = std::make_shared<FestivalSkin>();
    auto limitedSkin = std::make_shared<LimitedSkin>();

    Warrior warrior(defaultSkin);
    Mage mage(festivalSkin);
    Archer archer(limitedSkin);

    warrior.show();
    mage.show();
    archer.show();

    return 0;
}
