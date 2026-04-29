# 第1题：差旅费报销审批系统

## 1. 所选择的设计模式
职责链模式（Chain of Responsibility）。

说明：将“科长→处长→副校长→校长”串成审批链，请求按金额逐级传递，避免大量条件分支，后续可按规则增删审批节点。

## 2. 类图
```mermaid
classDiagram
    class ExpenseRequest {
      +applicant:string
      +amount:double
    }
    class Approver {
      <<abstract>>
      -name:string
      -next:Approver
      +setNext(next) void
      +process(req) void
      #canApprove(amount) bool
    }
    class SectionChief
    class DivisionChief
    class VicePrincipal
    class Principal

    Approver <|-- SectionChief
    Approver <|-- DivisionChief
    Approver <|-- VicePrincipal
    Approver <|-- Principal
    Approver --> Approver
    Approver --> ExpenseRequest
```

## 3. 核心代码
```cpp
void Approver::process(const ExpenseRequest& req) {
    if (canApprove(req.amount)) {
        doApprove(req);
    } else if (next_) {
        next_->process(req);
    }
}
```

完整实现见 `main.cpp`（含中文注释）。
