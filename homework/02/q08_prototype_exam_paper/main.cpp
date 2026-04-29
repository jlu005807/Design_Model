#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

struct StudentInfo {
    std::string id;
    std::string name;
};

struct Question {
    std::string type;
    int score = 0;
    std::string text;
    std::vector<std::string> options;
};

class ExamPaper {
public:
    ExamPaper() = default;
    explicit ExamPaper(std::vector<Question> questions) : questions_(std::move(questions)) {}

    // 原型模式核心：通过 clone 快速复制一份新试卷
    std::unique_ptr<ExamPaper> clone() const {
        return std::make_unique<ExamPaper>(*this);
    }

    void setStudentInfo(StudentInfo info) { student_ = std::move(info); }

    // 模拟按随机种子替换题目内容
    void randomizeQuestions(int seed) {
        for (size_t i = 0; i < questions_.size(); ++i) {
            questions_[i].text += " [变体#" + std::to_string(seed + static_cast<int>(i)) + "]";
        }
    }

    void print() const {
        std::cout << "========== 试卷 ==========\n";
        std::cout << "页眉: " << header_ << "\n";
        std::cout << "考生: " << student_.name << " (" << student_.id << ")\n";
        for (size_t i = 0; i < questions_.size(); ++i) {
            const auto& q = questions_[i];
            std::cout << (i + 1) << ". [" << q.type << "] (" << q.score << "分) " << q.text << "\n";
        }
        std::cout << "页脚: " << footer_ << "\n";
        std::cout << "==========================\n";
    }

private:
    std::string header_ = "2026春季期末考试";
    std::string footer_ = "请诚信考试，独立完成";
    StudentInfo student_;
    std::vector<Question> questions_;
};

int main() {
    // 原型试卷：固定结构（题型与分值）
    std::vector<Question> baseQuestions{
        {"单选题", 5, "设计模式用于解决什么问题？", {"A. 代码风格", "B. 复用设计经验", "C. 部署流程", "D. 网络协议"}},
        {"简答题", 15, "说明原型模式的核心思想。", {}}
    };

    ExamPaper prototype(baseQuestions);

    // 基于原型快速复制两份试卷
    auto paperA = prototype.clone();
    auto paperB = prototype.clone();

    paperA->setStudentInfo({"2026001", "张三"});
    paperB->setStudentInfo({"2026002", "李四"});

    // 每位考生的题目可单独变化，互不影响
    paperA->randomizeQuestions(100);
    paperB->randomizeQuestions(200);

    paperA->print();
    paperB->print();

    return 0;
}
