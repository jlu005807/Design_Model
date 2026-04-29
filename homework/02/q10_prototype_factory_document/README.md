# 第10题：文档模板系统（综合应用）

## 题目描述

**题目描述：**
某在线文档编辑系统需要支持多种文档模板（简历模板、报告模板、信件模板）。

**业务需求：**
- 每种模板包含固定的样式和结构
- 用户可以选择模板快速生成新文档，并允许修改部分内容（标题、正文）
- 能够方便地增加新模板
- **创建文档时无需知道具体模板类**
- **复用模板对象**，避免重复加载模板资源（图片、样式表）

**设计要求：**
综合使用**两种创建型模式**实现该文档创建模块。

**要求：**
1. 写出所使用的**两种设计模式**的名称
2. 画出类图
3. 给出核心代码
4. 简要说明它们如何协作

## 1. 所使用的两种设计模式
1. 原型模式（Prototype）  
2. 工厂方法模式（Factory Method）

## 2. 类图
```mermaid
classDiagram
    class Document {
      <<abstract>>
      +clone() Document
      +setTitle(title:string) void
      +setBody(body:string) void
      +render() void
    }
    class ResumeDocument
    class ReportDocument
    class LetterDocument
    class DocumentFactory {
      <<abstract>>
      +createDocument(title, body) Document
      #prototype() Document&
    }
    class ResumeFactory
    class ReportFactory
    class LetterFactory
    class FactoryRegistry

    Document <|-- ResumeDocument
    Document <|-- ReportDocument
    Document <|-- LetterDocument
    DocumentFactory <|-- ResumeFactory
    DocumentFactory <|-- ReportFactory
    DocumentFactory <|-- LetterFactory
    FactoryRegistry --> DocumentFactory
```

## 3. 核心代码
```cpp
class DocumentFactory {
public:
    std::unique_ptr<Document> createDocument(const std::string& title, const std::string& body) {
        auto doc = prototype().clone();  // Prototype
        doc->setTitle(title);
        doc->setBody(body);
        return doc;
    }
protected:
    virtual Document& prototype() = 0; // Factory Method
};
```

## 4. 两种模式如何协作
- 工厂方法隐藏具体模板类，客户端只按类型取工厂创建文档。  
- 每个具体工厂内部缓存一个模板原型对象，创建时通过 `clone()` 复制。  
- 因此实现了“创建时无需知道具体模板类”与“复用模板对象避免重复加载资源”。

完整实现见 `main.cpp`（含中文注释）。
