#include <iostream>
#include <memory>
#include <string>
#include <vector>

class MenuComponent {
public:
    virtual ~MenuComponent() = default;

    virtual void add(std::shared_ptr<MenuComponent>) {}
    virtual void print(int depth = 0) const = 0;
};

class MenuItem : public MenuComponent {
public:
    explicit MenuItem(std::string name) : name_(std::move(name)) {}

    void print(int depth = 0) const override {
        std::cout << std::string(depth * 2, ' ') << "- 菜式: " << name_ << "\n";
    }

private:
    std::string name_;
};

class Menu : public MenuComponent {
public:
    explicit Menu(std::string name) : name_(std::move(name)) {}

    void add(std::shared_ptr<MenuComponent> component) override {
        children_.push_back(std::move(component));
    }

    void print(int depth = 0) const override {
        std::cout << std::string(depth * 2, ' ') << "[菜单] " << name_ << "\n";
        for (const auto& child : children_) {
            child->print(depth + 1);
        }
    }

private:
    std::string name_;
    std::vector<std::shared_ptr<MenuComponent>> children_;
};

int main() {
    auto allMenu = std::make_shared<Menu>("所有菜单");

    auto pancakeMenu = std::make_shared<Menu>("煎饼屋菜单");
    pancakeMenu->add(std::make_shared<MenuItem>("菜式1"));
    pancakeMenu->add(std::make_shared<MenuItem>("菜式2"));

    auto restaurantMenu = std::make_shared<Menu>("餐厅菜单");
    restaurantMenu->add(std::make_shared<MenuItem>("菜式n"));

    auto dessertMenu = std::make_shared<Menu>("甜点菜单");
    dessertMenu->add(std::make_shared<MenuItem>("菜式u"));
    dessertMenu->add(std::make_shared<MenuItem>("菜式y"));
    restaurantMenu->add(dessertMenu);

    auto cafeMenu = std::make_shared<Menu>("咖啡厅菜单");
    cafeMenu->add(std::make_shared<MenuItem>("菜式r"));
    cafeMenu->add(std::make_shared<MenuItem>("菜式t"));

    allMenu->add(pancakeMenu);
    allMenu->add(restaurantMenu);
    allMenu->add(cafeMenu);

    allMenu->print();
    return 0;
}
