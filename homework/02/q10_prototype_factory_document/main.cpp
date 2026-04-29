#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>

class Document {
public:
    virtual ~Document() = default;
    virtual std::unique_ptr<Document> clone() const = 0;
    virtual std::string templateName() const = 0;
    virtual std::string styleInfo() const = 0;

    void setTitle(const std::string& title) { title_ = title; }
    void setBody(const std::string& body) { body_ = body; }

    void render() const {
        std::cout << "模板: " << templateName() << "\n";
        std::cout << "样式: " << styleInfo() << "\n";
        std::cout << "标题: " << title_ << "\n";
        std::cout << "正文: " << body_ << "\n";
        std::cout << "资源标识: " << assetTag_ << "\n";
        std::cout << "---------------------------\n";
    }

protected:
    std::string title_ = "未命名标题";
    std::string body_ = "未命名正文";
    std::string assetTag_;
};

class ResumeDocument : public Document {
public:
    ResumeDocument() { assetTag_ = "ResumeAssets(v1)"; }
    std::unique_ptr<Document> clone() const override { return std::make_unique<ResumeDocument>(*this); }
    std::string templateName() const override { return "简历模板"; }
    std::string styleInfo() const override { return "双栏布局 + 蓝灰配色"; }
};

class ReportDocument : public Document {
public:
    ReportDocument() { assetTag_ = "ReportAssets(v1)"; }
    std::unique_ptr<Document> clone() const override { return std::make_unique<ReportDocument>(*this); }
    std::string templateName() const override { return "报告模板"; }
    std::string styleInfo() const override { return "目录页 + 章节样式"; }
};

class LetterDocument : public Document {
public:
    LetterDocument() { assetTag_ = "LetterAssets(v1)"; }
    std::unique_ptr<Document> clone() const override { return std::make_unique<LetterDocument>(*this); }
    std::string templateName() const override { return "信件模板"; }
    std::string styleInfo() const override { return "抬头 + 落款格式"; }
};

// 工厂方法抽象：封装“从某模板创建文档”的步骤
class DocumentFactory {
public:
    virtual ~DocumentFactory() = default;

    std::unique_ptr<Document> createDocument(const std::string& title, const std::string& body) {
        // 原型模式：复用缓存原型并克隆
        auto doc = prototype().clone();
        doc->setTitle(title);
        doc->setBody(body);
        return doc;
    }

protected:
    virtual Document& prototype() = 0;
};

class ResumeFactory : public DocumentFactory {
protected:
    Document& prototype() override { return prototype_; }

private:
    ResumeDocument prototype_;  // 缓存原型，避免重复加载模板资源
};

class ReportFactory : public DocumentFactory {
protected:
    Document& prototype() override { return prototype_; }

private:
    ReportDocument prototype_;
};

class LetterFactory : public DocumentFactory {
protected:
    Document& prototype() override { return prototype_; }

private:
    LetterDocument prototype_;
};

class FactoryRegistry {
public:
    void registerFactory(const std::string& type, std::unique_ptr<DocumentFactory> factory) {
        factories_[type] = std::move(factory);
    }

    std::unique_ptr<Document> create(const std::string& type,
                                     const std::string& title,
                                     const std::string& body) const {
        auto it = factories_.find(type);
        if (it == factories_.end()) {
            throw std::invalid_argument("不支持的模板类型: " + type);
        }
        return it->second->createDocument(title, body);
    }

private:
    std::unordered_map<std::string, std::unique_ptr<DocumentFactory>> factories_;
};

int main() {
    FactoryRegistry registry;
    registry.registerFactory("resume", std::make_unique<ResumeFactory>());
    registry.registerFactory("report", std::make_unique<ReportFactory>());
    registry.registerFactory("letter", std::make_unique<LetterFactory>());

    auto doc1 = registry.create("resume", "张三-后端工程师简历", "5年C++开发经验，熟悉设计模式。");
    auto doc2 = registry.create("report", "Q1项目复盘报告", "本季度系统稳定性提升 30%。");
    auto doc3 = registry.create("letter", "致合作方函", "感谢贵司支持，期待继续合作。");

    doc1->render();
    doc2->render();
    doc3->render();

    return 0;
}
