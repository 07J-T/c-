#include "QuestionBank.h"
#include "Rectangle.h"
#include "Square.h"
#include "Circle.h"
#include "Triangle.h"
#include "Trapezoid.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

QuestionBank::QuestionBank(string name)
    : m_bankName(name), m_questionCount(0), m_totalScore(0), m_doneCount(0)
{
    srand((unsigned int)time(NULL));
}

QuestionBank::~QuestionBank()
{
    for (int i = 0; i < m_questionCount; i++)
        delete m_questions[i];
}

// 随机生成一种图形
Shape* QuestionBank::createRandomShape(int id)
{
    int type = rand() % 5;
    switch (type)
    {
    case 0: // 正方形
        return new Square(id, rand() % 20 + 1);
    case 1: // 长方形
        return new Rectangle(id, rand() % 20 + 1, rand() % 20 + 1);
    case 2: // 圆形
        return new Circle(id, rand() % 15 + 1);
    case 3: // 三角形（保证合法）
    {
        double a, b, c;
        do {
            a = rand() % 15 + 1;
            b = rand() % 15 + 1;
            c = rand() % 15 + 1;
        } while (!(a + b > c && a + c > b && b + c > a));
        return new Triangle(id, a, b, c);
    }
    case 4: // 梯形
        return new Trapezoid(id, rand() % 10 + 1, rand() % 10 + 11,
            rand() % 10 + 1, rand() % 10 + 1, rand() % 10 + 1);
    default:
        return new Square(id, 5);
    }
}

void QuestionBank::generateQuestions(int count)
{
    if (count > MAX_QUESTION) count = MAX_QUESTION;
    // 清空旧题目
    for (int i = 0; i < m_questionCount; i++)
        delete m_questions[i];
    m_questionCount = m_totalScore = m_doneCount = 0;

    for (int i = 1; i <= count; i++)
        m_questions[m_questionCount++] = createRandomShape(i);
    cout << "成功生成" << count << "道题目！" << endl;
}

void QuestionBank::answerQuestion(int id, double userPeri, double userArea)
{
    int index = id - 1;
    if (index < 0 || index >= m_questionCount)
    {
        cout << "题号无效！" << endl;
        return;
    }
    if (m_questions[index]->isAnswered())
    {
        cout << "该题已作答！" << endl;
        return;
    }
    m_questions[index]->setUserAnswer(userPeri, userArea);
    int score = m_questions[index]->getScore();
    m_totalScore += score;
    m_doneCount++;
    cout << "第" << id << "题作答完成，得分：" << score << "分" << endl;
}

void QuestionBank::showAllQuestions()
{
    cout << "\n===== " << m_bankName << " 总题数：" << m_questionCount << " =====" << endl;
    for (int i = 0; i < m_questionCount; i++)
    {
        m_questions[i]->printQuestion();
        cout << "-------------------------" << endl;
    }
}

bool QuestionBank::showQuestion(int id)
{
    int index = id - 1;
    if (index < 0 || index >= m_questionCount)
    {
        cout << "找不到该题号！" << endl;
        return false;
    }
    m_questions[index]->printQuestion();
    return true;
}

int QuestionBank::getTotalScore() { return m_totalScore; }
double QuestionBank::getAvgScore()
{
    return m_doneCount == 0 ? 0 : (double)m_totalScore / m_doneCount;
}
int QuestionBank::getDoneCount() { return m_doneCount; }
int QuestionBank::getQuestionCount() { return m_questionCount; }
string QuestionBank::getBankName() { return m_bankName; }
