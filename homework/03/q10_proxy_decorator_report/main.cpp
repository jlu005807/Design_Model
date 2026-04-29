#include <chrono>
#include <iostream>
#include <memory>
#include <string>
#include <thread>

class IReport {
public:
    virtual ~IReport() = default;
    virtual std::string render() = 0;
};

// 真实报表：创建成本高（模拟数据库加载）
class RealSalesReport : public IReport {
public:
    RealSalesReport() {
        std::cout << "[RealReport] 开始从数据库加载大型销售报表...\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        data_ = "销售报表数据(大对象)";
        std::cout << "[RealReport] 报表加载完成\n";
    }

    std::string render() override {
        return data_;
    }

private:
    std::string data_;
};

// 代理：延迟加载真实对象
class SalesReportProxy : public IReport {
public:
    std::string render() override {
        if (!real_) {
            real_ = std::make_unique<RealSalesReport>();
        }
        return real_->render();
    }

private:
    std::unique_ptr<RealSalesReport> real_;
};

// 装饰器基类
class ReportDecorator : public IReport {
public:
    explicit ReportDecorator(std::shared_ptr<IReport> inner) : inner_(std::move(inner)) {}

protected:
    std::shared_ptr<IReport> inner_;
};

class HeaderDecorator : public ReportDecorator {
public:
    HeaderDecorator(std::shared_ptr<IReport> inner, std::string company)
        : ReportDecorator(std::move(inner)), company_(std::move(company)) {}

    std::string render() override {
        return "[页眉] " + company_ + "\n" + inner_->render();
    }

private:
    std::string company_;
};

class FooterDecorator : public ReportDecorator {
public:
    FooterDecorator(std::shared_ptr<IReport> inner, int page)
        : ReportDecorator(std::move(inner)), page_(page) {}

    std::string render() override {
        return inner_->render() + "\n[页脚] 第" + std::to_string(page_) + "页";
    }

private:
    int page_;
};

class WatermarkDecorator : public ReportDecorator {
public:
    WatermarkDecorator(std::shared_ptr<IReport> inner, std::string text)
        : ReportDecorator(std::move(inner)), text_(std::move(text)) {}

    std::string render() override {
        return inner_->render() + "\n[水印] " + text_;
    }

private:
    std::string text_;
};

class LogoDecorator : public ReportDecorator {
public:
    LogoDecorator(std::shared_ptr<IReport> inner, std::string logo)
        : ReportDecorator(std::move(inner)), logo_(std::move(logo)) {}

    std::string render() override {
        return "[Logo] " + logo_ + "\n" + inner_->render();
    }

private:
    std::string logo_;
};

int main() {
    std::shared_ptr<IReport> report = std::make_shared<SalesReportProxy>();

    // 动态组合装饰
    report = std::make_shared<HeaderDecorator>(report, "某某科技有限公司");
    report = std::make_shared<FooterDecorator>(report, 1);
    report = std::make_shared<WatermarkDecorator>(report, "机密");
    report = std::make_shared<LogoDecorator>(report, "CompanyLogo");

    std::cout << "第一次查看报表:\n" << report->render() << "\n\n";
    std::cout << "第二次查看报表(不再重复加载):\n" << report->render() << "\n";

    return 0;
}
