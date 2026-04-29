# 第8题：试卷生成系统（原型模式）

## 题目描述

**题目描述：**
某在线考试系统需要生成大量相似的试卷对象。

**业务特点：**
- 每份试卷包含相同的**试题结构**（题型、分值分布）
- 不同考生的试卷中试题的**具体内容**（题目文本、选项）可能随机生成
- 试卷的页眉、页脚包含**考生个人信息**（可变部分）
- 每次都重新构造一份试卷，性能开销大

**设计要求：**
- 基于一份原型试卷**快速创建**新试卷
- 能够修改其中的**可变部分**（考生信息、随机题目）
- 确保**考生信息独立**（互不影响）

**要求：**
1. 写出模式名称
2. 画出类图
3. 给出核心代码
4. 简要说明如何确保考生信息独立

## 1. 所选择的设计模式
原型模式（Prototype）。

说明：先构建一份“结构固定”的原型试卷，然后通过 `clone()` 快速复制新试卷，再修改可变信息（考生信息、题目变体）。

## 2. 类图
```mermaid
classDiagram
    class ExamPaper {
      -header:string
      -footer:string
      -student:StudentInfo
      -questions:vector~Question~
      +clone() ExamPaper
      +setStudentInfo(info:StudentInfo) void
      +randomizeQuestions(seed:int) void
      +print() void
    }
    class StudentInfo {
      +id:string
      +name:string
    }
    class Question {
      +type:string
      +score:int
      +text:string
      +options:vector~string~
    }

    ExamPaper --> StudentInfo
    ExamPaper --> Question
```

## 3. 核心代码
```cpp
class ExamPaper {
public:
    std::unique_ptr<ExamPaper> clone() const {
        return std::make_unique<ExamPaper>(*this);
    }
    void setStudentInfo(StudentInfo info) { student_ = std::move(info); }
    void randomizeQuestions(int seed) { /* 修改可变部分 */ }
};
```

## 4. 如何确保考生信息独立
`clone()` 使用值语义复制（`StudentInfo`、`std::vector<Question>` 都是独立副本），每份试卷都有自己的一套考生信息与题目内容，修改 A 不会影响 B。

完整实现见 `main.cpp`（含中文注释）。
