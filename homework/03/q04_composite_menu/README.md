# 第4题：酒店菜单层次结构设计

## 1. 所选择的设计模式
组合模式（Composite）。

说明：菜单（容器）和菜式（叶子）实现统一抽象，客户端可一致处理“菜单中包含菜单或菜式”的递归结构。

## 2. 类图
```mermaid
classDiagram
    class MenuComponent {
      <<abstract>>
      +add(component) void
      +print(depth:int) void
    }
    class Menu
    class MenuItem

    MenuComponent <|-- Menu
    MenuComponent <|-- MenuItem
    Menu --> MenuComponent
```

## 3. 核心代码
```cpp
class Menu : public MenuComponent {
public:
    void add(std::shared_ptr<MenuComponent> component) override {
        children_.push_back(std::move(component));
    }
    void print(int depth = 0) const override {
        for (const auto& child : children_) child->print(depth + 1);
    }
private:
    std::vector<std::shared_ptr<MenuComponent>> children_;
};
```

完整实现见 `main.cpp`（含中文注释）。
