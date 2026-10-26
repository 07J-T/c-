#include <iostream>
#include "QuestionBank.h"
using namespace std;

int main()
{
    cout << "===== 几何图形题库系统 =====" << endl;
    QuestionBank bank("几何图形练习题库");

    int n;
    cout << "请输入本次练习的题目数量：";
    cin >> n;
    while (n <= 0)
    {
        cout << "题目数必须大于0，请重新输入：";
        cin >> n;
    }

    bank.generateQuestions(n);

    // 答题环节
    cout << "\n===== 开始答题 =====" << endl;
    for (int i = 1; i <= n; i++)
    {
        cout << "\n第" << i << "题：" << endl;
        bank.showQuestion(i);
        double peri, area;
        cout << "请输入周长：";
        cin >> peri;
        cout << "请输入面积：";
        cin >> area;
        bank.answerQuestion(i, peri, area);
    }

    // 成绩汇总
    cout << "\n===== 答题结束 =====" << endl;
    cout << "已完成：" << bank.getDoneCount() << " / " << bank.getQuestionCount() << " 题" << endl;
    cout << "总得分：" << bank.getTotalScore() << " 分" << endl;
    cout << "平均分：" << bank.getAvgScore() << " 分" << endl;

    // 回看功能
    char ch;
    cout << "\n是否查看全部题目详情？(y/n)：";
    cin >> ch;
    if (ch == 'y' || ch == 'Y')
        bank.showAllQuestions();

    int id;
    cout << "\n输入题号可单独查看（输入0退出）：";
    while (cin >> id && id != 0)
    {
        bank.showQuestion(id);
        cout << "\n继续输入题号（输入0退出）：";
    }

    cout << "程序退出，感谢使用！" << endl;
    return 0;
}
