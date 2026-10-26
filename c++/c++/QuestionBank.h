#pragma once
#include "Shape.h"
#include <string>
using namespace std;

#define MAX_QUESTION 50

class QuestionBank
{
private:
    Shape* m_questions[MAX_QUESTION]; // 基类指针数组，支持多态
    string m_bankName;
    int m_questionCount;
    int m_totalScore;
    int m_doneCount;

    Shape* createRandomShape(int id); // 随机生成图形

public:
    QuestionBank(string name);
    ~QuestionBank();

    void generateQuestions(int count); // 批量生成随机题目
    void answerQuestion(int id, double userPeri, double userArea);
    void showAllQuestions();
    bool showQuestion(int id);

    int getTotalScore();
    double getAvgScore();
    int getDoneCount();
    int getQuestionCount();
    string getBankName();
};
