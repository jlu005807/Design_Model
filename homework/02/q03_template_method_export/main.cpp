#include <iostream>
#include <string>
#include <vector>

struct ExportHeader {
    std::string branchId;
    std::string date;
};

struct ExportBodyRow {
    std::string tableName;
    std::vector<std::string> fields;
};

struct ExportFooter {
    std::string operatorName;
};

// 抽象类：定义导出流程骨架（模板方法）
class DataExporter {
public:
    virtual ~DataExporter() = default;

    // 模板方法：流程固定，细节由子类实现
    void exportData(const ExportHeader& header,
                    const std::vector<ExportBodyRow>& rows,
                    const ExportFooter& footer) const {
        beginDocument();
        writeHeader(header);
        writeBody(rows);
        writeFooter(footer);
        endDocument();
    }

protected:
    virtual void writeHeader(const ExportHeader& header) const = 0;
    virtual void writeBody(const std::vector<ExportBodyRow>& rows) const = 0;
    virtual void writeFooter(const ExportFooter& footer) const = 0;

    virtual void beginDocument() const { std::cout << "===== 导出开始 =====\n"; }
    virtual void endDocument() const { std::cout << "===== 导出结束 =====\n"; }
};

class TextExporter : public DataExporter {
protected:
    void writeHeader(const ExportHeader& header) const override {
        // 文本格式：逗号分隔
        std::cout << "Header: " << header.branchId << "," << header.date << "\n";
    }

    void writeBody(const std::vector<ExportBodyRow>& rows) const override {
        for (const auto& row : rows) {
            std::cout << "Table: " << row.tableName << "\n";
            for (const auto& field : row.fields) {
                std::cout << field << "\n";
            }
        }
    }

    void writeFooter(const ExportFooter& footer) const override {
        std::cout << "Footer: " << footer.operatorName << "\n";
    }
};

class XmlExporter : public DataExporter {
protected:
    void beginDocument() const override { std::cout << "<Export>\n"; }

    void writeHeader(const ExportHeader& header) const override {
        std::cout << "  <Header branch=\"" << header.branchId
                  << "\" date=\"" << header.date << "\" />\n";
    }

    void writeBody(const std::vector<ExportBodyRow>& rows) const override {
        std::cout << "  <Body>\n";
        for (const auto& row : rows) {
            std::cout << "    <Table name=\"" << row.tableName << "\">\n";
            for (const auto& field : row.fields) {
                std::cout << "      <Row>" << field << "</Row>\n";
            }
            std::cout << "    </Table>\n";
        }
        std::cout << "  </Body>\n";
    }

    void writeFooter(const ExportFooter& footer) const override {
        std::cout << "  <Footer operator=\"" << footer.operatorName << "\" />\n";
    }

    void endDocument() const override { std::cout << "</Export>\n"; }
};

int main() {
    ExportHeader header{"Branch-001", "2026-04-12"};
    std::vector<ExportBodyRow> rows{
        {"Orders", {"1001,张三,299.0", "1002,李四,188.5"}},
        {"Users", {"u01,Tom,VIP", "u02,Alice,Normal"}}
    };
    ExportFooter footer{"系统管理员"};

    std::cout << "请选择导出格式（text/xml）:\n";
    std::string format;
    std::cin >> format;

    if (format == "text") {
        TextExporter exporter;
        exporter.exportData(header, rows, footer);
    } else if (format == "xml") {
        XmlExporter exporter;
        exporter.exportData(header, rows, footer);
    } else {
        std::cerr << "不支持的格式\n";
        return 1;
    }

    return 0;
}
