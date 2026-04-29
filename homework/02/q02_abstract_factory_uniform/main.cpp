#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

// 秋季校服产品接口
class AutumnUniform {
public:
    virtual ~AutumnUniform() = default;
    virtual std::string description() const = 0;
};

// 夏季校服产品接口
class SummerUniform {
public:
    virtual ~SummerUniform() = default;
    virtual std::string description() const = 0;
};

class OneMiddleAutumnUniform : public AutumnUniform {
public:
    std::string description() const override { return "一中秋季校服：长袖上衣 + 秋季长裤"; }
};

class OneMiddleSummerUniform : public SummerUniform {
public:
    std::string description() const override { return "一中夏季校服：短袖衬衣 + 短袖T恤 + 夏季长裤 + 短裤"; }
};

class TwoMiddleAutumnUniform : public AutumnUniform {
public:
    std::string description() const override { return "二中秋季校服：学院风长袖外套 + 秋季长裤"; }
};

class TwoMiddleSummerUniform : public SummerUniform {
public:
    std::string description() const override { return "二中夏季校服：短袖衬衣 + 运动T恤 + 夏季长裤 + 短裤"; }
};

class ThreeMiddleAutumnUniform : public AutumnUniform {
public:
    std::string description() const override { return "三中秋季校服：立领长袖上衣 + 秋季长裤"; }
};

class ThreeMiddleSummerUniform : public SummerUniform {
public:
    std::string description() const override { return "三中夏季校服：短袖衬衣 + 透气T恤 + 夏季长裤 + 短裤"; }
};

// 抽象工厂：同一学校的秋/夏产品作为一个产品族创建
class UniformFactory {
public:
    virtual ~UniformFactory() = default;
    virtual std::unique_ptr<AutumnUniform> createAutumnUniform() const = 0;
    virtual std::unique_ptr<SummerUniform> createSummerUniform() const = 0;
};

class OneMiddleFactory : public UniformFactory {
public:
    std::unique_ptr<AutumnUniform> createAutumnUniform() const override {
        return std::make_unique<OneMiddleAutumnUniform>();
    }

    std::unique_ptr<SummerUniform> createSummerUniform() const override {
        return std::make_unique<OneMiddleSummerUniform>();
    }
};

class TwoMiddleFactory : public UniformFactory {
public:
    std::unique_ptr<AutumnUniform> createAutumnUniform() const override {
        return std::make_unique<TwoMiddleAutumnUniform>();
    }

    std::unique_ptr<SummerUniform> createSummerUniform() const override {
        return std::make_unique<TwoMiddleSummerUniform>();
    }
};

class ThreeMiddleFactory : public UniformFactory {
public:
    std::unique_ptr<AutumnUniform> createAutumnUniform() const override {
        return std::make_unique<ThreeMiddleAutumnUniform>();
    }

    std::unique_ptr<SummerUniform> createSummerUniform() const override {
        return std::make_unique<ThreeMiddleSummerUniform>();
    }
};

class FactorySelector {
public:
    static std::unique_ptr<UniformFactory> select(const std::string& school) {
        if (school == "一中") return std::make_unique<OneMiddleFactory>();
        if (school == "二中") return std::make_unique<TwoMiddleFactory>();
        if (school == "三中") return std::make_unique<ThreeMiddleFactory>();
        throw std::invalid_argument("不支持的学校: " + school);
    }
};

int main() {
    std::cout << "请输入：学校+季节（示例：一中+夏季）\n";
    std::string input;
    std::getline(std::cin, input);

    const auto pos = input.find('+');
    if (pos == std::string::npos) {
        std::cerr << "输入格式错误，必须是 学校+季节\n";
        return 1;
    }

    const std::string school = input.substr(0, pos);
    const std::string season = input.substr(pos + 1);

    try {
        auto factory = FactorySelector::select(school);

        if (season == "秋季") {
            auto uniform = factory->createAutumnUniform();
            std::cout << "生产结果: " << uniform->description() << std::endl;
        } else if (season == "夏季") {
            auto uniform = factory->createSummerUniform();
            std::cout << "生产结果: " << uniform->description() << std::endl;
        } else {
            throw std::invalid_argument("不支持的季节: " + season);
        }
    } catch (const std::exception& ex) {
        std::cerr << "错误: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}
