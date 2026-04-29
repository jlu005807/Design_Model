#include <iostream>
#include <memory>
#include <string>

class LexicalAnalyzer {
public:
    std::string analyze(const std::string& source) {
        return "TokenStream(" + source + ")";
    }
};

class SyntaxAnalyzer {
public:
    std::string parse(const std::string& tokens) {
        return "AST(" + tokens + ")";
    }
};

class SemanticAnalyzer {
public:
    std::string check(const std::string& ast) {
        return "Checked(" + ast + ")";
    }
};

class IntermediateCodeGenerator {
public:
    std::string generate(const std::string& semanticInfo) {
        return "IR(" + semanticInfo + ")";
    }
};

class Optimizer {
public:
    virtual ~Optimizer() = default;
    virtual std::string optimize(const std::string& ir) = 0;
};

class BasicOptimizer : public Optimizer {
public:
    std::string optimize(const std::string& ir) override {
        return "BasicOpt(" + ir + ")";
    }
};

class AggressiveOptimizer : public Optimizer {
public:
    std::string optimize(const std::string& ir) override {
        return "AggressiveOpt(" + ir + ")";
    }
};

class TargetCodeGenerator {
public:
    virtual ~TargetCodeGenerator() = default;
    virtual std::string generateTarget(const std::string& optimizedIR) = 0;
};

class X86CodeGenerator : public TargetCodeGenerator {
public:
    std::string generateTarget(const std::string& optimizedIR) override {
        return "X86(" + optimizedIR + ")";
    }
};

class ARMCodeGenerator : public TargetCodeGenerator {
public:
    std::string generateTarget(const std::string& optimizedIR) override {
        return "ARM(" + optimizedIR + ")";
    }
};

// 外观：对客户端屏蔽复杂子系统调用顺序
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

private:
    LexicalAnalyzer lexer_;
    SyntaxAnalyzer parser_;
    SemanticAnalyzer semantic_;
    IntermediateCodeGenerator irGen_;
};

int main() {
    CompilerFacade compiler;

    AggressiveOptimizer opt;
    X86CodeGenerator x86;
    ARMCodeGenerator arm;

    std::string source = "int main(){return 0;}";

    std::cout << "x86 目标码: " << compiler.compile(source, opt, x86) << "\n";
    std::cout << "ARM 目标码: " << compiler.compile(source, opt, arm) << "\n";
    return 0;
}
