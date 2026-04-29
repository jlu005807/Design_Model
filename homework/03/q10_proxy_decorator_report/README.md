# 第10题：大型销售报表（懒加载 + 动态装饰）

## 1. 所选择的设计模式
代理模式（Proxy） + 装饰器模式（Decorator）。

说明：
- 代理模式负责报表懒加载，只有首次查看才创建真实报表对象。
- 装饰器模式负责页眉/页脚/水印/Logo 的动态叠加与组合。

## 2. 类图
```mermaid
classDiagram
    class IReport {
      <<interface>>
      +render() string
    }
    class RealSalesReport
    class SalesReportProxy
    class ReportDecorator {
      <<abstract>>
      -inner:IReport
    }
    class HeaderDecorator
    class FooterDecorator
    class WatermarkDecorator
    class LogoDecorator

    IReport <|.. RealSalesReport
    IReport <|.. SalesReportProxy
    IReport <|-- ReportDecorator
    ReportDecorator <|-- HeaderDecorator
    ReportDecorator <|-- FooterDecorator
    ReportDecorator <|-- WatermarkDecorator
    ReportDecorator <|-- LogoDecorator
    SalesReportProxy --> RealSalesReport
    ReportDecorator --> IReport
```

## 3. 核心代码
```cpp
class SalesReportProxy : public IReport {
public:
    std::string render() override {
        if (!real_) real_ = std::make_unique<RealSalesReport>();
        return real_->render();
    }
private:
    std::unique_ptr<RealSalesReport> real_;
};

class WatermarkDecorator : public ReportDecorator {
public:
    std::string render() override {
        return inner_->render() + "\n[水印] 机密";
    }
};
```

完整实现见 `main.cpp`（含中文注释）。
