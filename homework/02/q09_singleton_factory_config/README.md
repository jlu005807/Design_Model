# 第9题：配置管理器（综合应用）

## 题目描述

**题目描述：**
某系统需要一个全局的配置管理器。

**功能需求：**
- 负责加载配置文件（XML/Properties）
- 提供配置项的访问
- 配置管理器在整个应用中**只能有一个实例**
- 配置项的**创建过程较为复杂**（需解析不同格式的文件）

**设计要求：**
综合使用**两种创建型模式**：
- 确保配置管理器唯一
- 能够灵活扩展对不同格式配置文件的解析

**要求：**
1. 写出所使用的**两种设计模式**的名称
2. 画出类图
3. 给出核心代码
4. 简要说明它们如何协作

## 1. 所使用的两种设计模式
1. 单例模式（Singleton）  
2. 工厂方法模式（Factory Method）

## 2. 类图
```mermaid
classDiagram
    class ConfigManager {
      -factories:Map~string,ParserFactory~
      -configs:Map~string,string~
      +instance() ConfigManager&
      +registerFactory(format, factory) void
      +load(format, raw) void
      +get(key) string
    }
    class ConfigParser {
      <<interface>>
      +parse(raw:string) Map~string,string~
    }
    class XmlConfigParser
    class PropertiesConfigParser
    class ParserFactory {
      <<interface>>
      +createParser() ConfigParser
    }
    class XmlParserFactory
    class PropertiesParserFactory

    ConfigParser <|.. XmlConfigParser
    ConfigParser <|.. PropertiesConfigParser
    ParserFactory <|.. XmlParserFactory
    ParserFactory <|.. PropertiesParserFactory
    ConfigManager --> ParserFactory
```

## 3. 核心代码
```cpp
class ConfigManager {
public:
    static ConfigManager& instance() {
        static ConfigManager manager;
        return manager;
    }
    void load(const std::string& format, const std::string& raw) {
        auto parser = factories_.at(format)->createParser();
        auto parsed = parser->parse(raw);
        for (const auto& kv : parsed) configs_[kv.first] = kv.second;
    }
private:
    ConfigManager() = default;
};
```

## 4. 两种模式如何协作
- 单例模式负责“全局唯一配置中心”。  
- 工厂方法负责“按配置格式创建对应解析器”。  
- `ConfigManager` 在 `load` 时调用工厂创建解析器，解析结果统一汇总到唯一配置中心中。

完整实现见 `main.cpp`（含中文注释）。
