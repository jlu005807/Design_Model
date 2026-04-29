#include <iostream>
#include <memory>
#include <string>

struct ExpenseRequest {
    std::string applicant;
    double amount;  // 单位：元
};

// 抽象审批者：定义职责链通用行为
class Approver {
public:
    explicit Approver(std::string name) : name_(std::move(name)) {}
    virtual ~Approver() = default;

    void setNext(std::shared_ptr<Approver> next) {
        next_ = std::move(next);
    }

    void process(const ExpenseRequest& req) {
        if (canApprove(req.amount)) {
            doApprove(req);
            return;
        }

        if (next_) {
            next_->process(req);
        } else {
            std::cout << "[审批失败] " << req.applicant << " 报销 "
                      << req.amount << " 元，暂无可处理领导。\n";
        }
    }

protected:
    virtual bool canApprove(double amount) const = 0;

    virtual void doApprove(const ExpenseRequest& req) {
        std::cout << "[审批通过] " << name_ << " 审批了 " << req.applicant
                  << " 的报销，金额：" << req.amount << " 元\n";
    }

protected:
    std::string name_;
    std::shared_ptr<Approver> next_;
};

class SectionChief : public Approver {
public:
    SectionChief() : Approver("科长") {}

protected:
    bool canApprove(double amount) const override {
        return amount < 10000.0;
    }
};

class DivisionChief : public Approver {
public:
    DivisionChief() : Approver("处长") {}

protected:
    bool canApprove(double amount) const override {
        return amount >= 10000.0 && amount < 50000.0;
    }
};

class VicePrincipal : public Approver {
public:
    VicePrincipal() : Approver("副校长") {}

protected:
    bool canApprove(double amount) const override {
        return amount >= 50000.0 && amount < 100000.0;
    }
};

class Principal : public Approver {
public:
    Principal() : Approver("校长") {}

protected:
    bool canApprove(double amount) const override {
        return amount >= 100000.0;
    }
};

int main() {
    auto sectionChief = std::make_shared<SectionChief>();
    auto divisionChief = std::make_shared<DivisionChief>();
    auto vicePrincipal = std::make_shared<VicePrincipal>();
    auto principal = std::make_shared<Principal>();

    // 组装审批职责链
    sectionChief->setNext(divisionChief);
    divisionChief->setNext(vicePrincipal);
    vicePrincipal->setNext(principal);

    sectionChief->process({"张三", 8000});
    sectionChief->process({"李四", 25000});
    sectionChief->process({"王五", 68000});
    sectionChief->process({"赵六", 150000});

    return 0;
}
