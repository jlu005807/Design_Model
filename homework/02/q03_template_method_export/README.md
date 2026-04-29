# 第3题：数据导出应用框架

**题目描述：**
小王正在设计一个导出数据的应用框架。客户要求：导出数据可能存储成不同的文件格式（文本格式、数据库备份形式、Excel格式、XML格式等）。

**文件结构规范：**
不管什么格式，导出数据文件都分成三个部分：

| 部分       | 描述信息                           | 文本格式要求                                               |
| ---------- | ---------------------------------- | ---------------------------------------------------------- |
| **文件头** | 分公司或门市点编号、导出数据的日期 | 中间用逗号分隔                                             |
| **文件体** | 表名称、分条描述数据               | 表名称单独占一行，数据描述一行算一条数据，字段间用逗号分隔 |
| **文件尾** | 输出人                             |                                                            |

**要求：**
1. 写出所选择的设计模式
2. 画出类图
3. 给出核心代码

---

## 1. 所选择的设计模式
模板方法模式（Template Method）。

说明：导出流程固定为“写文件头 -> 写文件体 -> 写文件尾”，不同格式只重写各步骤细节。

## 2. 类图
```mermaid
classDiagram
    class DataExporter {
      <<abstract>>
      +exportData(header, rows, footer)
      #writeHeader(header)
      #writeBody(rows)
      #writeFooter(footer)
    }
    class TextExporter
    class XmlExporter

    DataExporter <|-- TextExporter
    DataExporter <|-- XmlExporter
```

## 3. 核心代码
```cpp
class DataExporter {
public:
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
};
```

完整实现见 `main.cpp`（含中文注释）。
