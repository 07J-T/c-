#pragma once
#include "Shape.h"
#include <string>
#include <vector>
using namespace std;
class QuestionBank
{
private:
    vector<Shape*> m_questions; // 替换为基类指针vector，支持多态
    string m_bankName;//保存题库名字
    int m_questionCount;//m_questions.size()手动记录总题数的变量
    int m_totalScore;//所有已经作答题目加起来的总得分
    int m_doneCount;//已答完题目数
    Shape* createRandomShape(int id); // 随机生成图形
public:
    QuestionBank(string name);
    ~QuestionBank();
    void generateQuestions(int count); // 批量生成随机题目
    bool deleteQuestion(int id);//  删除指定题号，erase迭代器
    void answerQuestion(int id, double userPeri, double userArea, double costTime); //【修改增加耗时参数】
    void showAllQuestions();//打印题库里全部题目
    bool showQuestion(int id);//展示单独一道题，题号 id
    int getTotalScore();
    double getAvgScore();
    int getDoneCount()const;
    int getQuestionCount();
    string getBankName();
    Shape* getQuestionPtr(int id);//根据题号 id，返回这道题的 Shape 对象指针；菜单 5 对比得分功能调用这个函数
    void clearAll(); //  清空vector，释放资源
    //========存档、读档【修改，读写做题时间】========
    bool saveToFile(const string& fileName);
    bool loadFromFile(const string& fileName);
    void redoAll();     //全部题目重置，重新做
    void redoWrongOnly();//只重置错题（得分为0）

    //【新增统计接口】
    int getCorrectCount()const; //完全做对的题目（得10分）
    double getTotalSpendTime()const; //所有已答题总耗时
    double getAccuracyRate()const; //正确率：完全做对题 / 已答题数
};
