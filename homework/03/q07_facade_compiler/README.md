# 第7题：编译器统一接口设计

## 1. 所选择的设计模式
外观模式（Facade）。

说明：将词法、语法、语义、中间代码、优化、目标码生成等复杂子系统封装为一个统一入口 `CompilerFacade`，降低客户端耦合。

## 2. 类图
```mermaid
classDiagram
    class CompilerFacade {
      +compile(source, optimizer, targetGenerator) string
    }
    class LexicalAnalyzer
    class SyntaxAnalyzer
    class SemanticAnalyzer
    class IntermediateCodeGenerator
    class Optimizer {
      <<interface>>
      +optimize(ir:string) string
    }
    class TargetCodeGenerator {
      <<interface>>
      +generateTarget(ir:string) string
    }

    CompilerFacade --> LexicalAnalyzer
    CompilerFacade --> SyntaxAnalyzer
    CompilerFacade --> SemanticAnalyzer
    CompilerFacade --> IntermediateCodeGenerator
    CompilerFacade --> Optimizer
    CompilerFacade --> TargetCodeGenerator
```

## 3. 核心代码
```cpp
class CompilerFacade {
public:
    std::string compile(const std::string& source,
                        Optimizer& optimizer,
                        TargetCodeGenerator& targetGenerator) {
        auto tokens = lexer_.analyze(source);
        auto ast = parser_.parse(tokens);
        auto checked = semantic_.check(ast);
        auto ir = irGen_.generate(checked);
        auto optimized = optimizer.optimize(ir);
        return targetGenerator.generateTarget(optimized);
    }
};
```

完整实现见 `main.cpp`（含中文注释）。
