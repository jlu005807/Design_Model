#include <iostream>
#include <memory>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>

class ConfigParser {
public:
    virtual ~ConfigParser() = default;
    virtual std::unordered_map<std::string, std::string> parse(const std::string& raw) const = 0;
};

class XmlConfigParser : public ConfigParser {
public:
    std::unordered_map<std::string, std::string> parse(const std::string& raw) const override {
        std::unordered_map<std::string, std::string> result;
        std::regex pattern(R"XML(<entry\s+key="([^"]+)">([^<]+)</entry>)XML");
        auto begin = std::sregex_iterator(raw.begin(), raw.end(), pattern);
        auto end = std::sregex_iterator();
        for (auto it = begin; it != end; ++it) {
            result[(*it)[1].str()] = (*it)[2].str();
        }
        return result;
    }
};

class PropertiesConfigParser : public ConfigParser {
public:
    std::unordered_map<std::string, std::string> parse(const std::string& raw) const override {
        std::unordered_map<std::string, std::string> result;
        std::istringstream iss(raw);
        std::string line;
        while (std::getline(iss, line)) {
            if (line.empty() || line[0] == '#') {
                continue;
            }
            const auto pos = line.find('=');
            if (pos != std::string::npos) {
                result[line.substr(0, pos)] = line.substr(pos + 1);
            }
        }
        return result;
    }
};

// 工厂方法抽象
class ParserFactory {
public:
    virtual ~ParserFactory() = default;
    virtual std::unique_ptr<ConfigParser> createParser() const = 0;
};

class XmlParserFactory : public ParserFactory {
public:
    std::unique_ptr<ConfigParser> createParser() const override {
        return std::make_unique<XmlConfigParser>();
    }
};

class PropertiesParserFactory : public ParserFactory {
public:
    std::unique_ptr<ConfigParser> createParser() const override {
        return std::make_unique<PropertiesConfigParser>();
    }
};

// 单例：全局唯一配置管理器
class ConfigManager {
public:
    static ConfigManager& instance() {
        static ConfigManager manager;
        return manager;
    }

    void registerFactory(const std::string& format, std::unique_ptr<ParserFactory> factory) {
        factories_[format] = std::move(factory);
    }

    void load(const std::string& format, const std::string& raw) {
        auto it = factories_.find(format);
        if (it == factories_.end()) {
            throw std::invalid_argument("未注册解析器格式: " + format);
        }
        auto parser = it->second->createParser();
        auto parsed = parser->parse(raw);
        for (const auto& kv : parsed) {
            configs_[kv.first] = kv.second;
        }
    }

    std::string get(const std::string& key) const {
        auto it = configs_.find(key);
        if (it == configs_.end()) {
            throw std::out_of_range("配置项不存在: " + key);
        }
        return it->second;
    }

    void printAll() const {
        std::cout << "当前配置:\n";
        for (const auto& kv : configs_) {
            std::cout << "  " << kv.first << " = " << kv.second << "\n";
        }
    }

    ConfigManager(const ConfigManager&) = delete;
    ConfigManager& operator=(const ConfigManager&) = delete;

private:
    ConfigManager() = default;

private:
    std::unordered_map<std::string, std::unique_ptr<ParserFactory>> factories_;
    std::unordered_map<std::string, std::string> configs_;
};

int main() {
    auto& manager = ConfigManager::instance();
    manager.registerFactory("xml", std::make_unique<XmlParserFactory>());
    manager.registerFactory("properties", std::make_unique<PropertiesParserFactory>());

    const std::string xmlRaw =
        "<config>\n"
        "  <entry key=\"db.host\">127.0.0.1</entry>\n"
        "  <entry key=\"db.port\">3306</entry>\n"
        "</config>";

    const std::string propertiesRaw =
        "app.name=PatternDemo\n"
        "app.env=prod\n";

    manager.load("xml", xmlRaw);
    manager.load("properties", propertiesRaw);

    manager.printAll();
    std::cout << "读取 app.name: " << manager.get("app.name") << "\n";

    return 0;
}
