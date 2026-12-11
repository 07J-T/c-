#include "QuestionBank.h"
#include "Rectangle.h"
#include "Square.h"
#include "Circle.h"
#include "Triangle.h"
#include "Trapezoid.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <fstream>

QuestionBank::QuestionBank(string name)
    : m_bankName(name), m_questionCount(0), m_totalScore(0), m_doneCount(0)
{
    srand((unsigned int)time(NULL));
}
QuestionBank::~QuestionBank()
{
    clearAll();
}
// 清空全部题目，释放内存 + vector::clear
void QuestionBank::clearAll()
{
    // 遍历vector释放每个Shape对象
    for (auto iter = m_questions.begin(); iter != m_questions.end(); ++iter)
    {
        delete* iter;
    }
    m_questions.clear();
    m_totalScore = 0;
    m_doneCount = 0;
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
// 批量生成，push_back加入vector
void QuestionBank::generateQuestions(int count)
{
    // 不自动清空，你可以选择追加；如果想要每次生成先清空，取消下面注释
    // clearAll();
    int newId = m_questions.size() + 1;
    for (int i = 0; i < count; i++)
    {
        Shape* p = createRandomShape(newId++);
        m_questions.push_back(p);  //  push_back 末尾添加
    }
    cout << "成功生成" << count << "道题目！当前总题数：" << m_questions.size() << endl;
}
//  删除指定题号，使用erase+迭代器（实验要求）
bool QuestionBank::deleteQuestion(int id)
{
    for (auto iter = m_questions.begin(); iter != m_questions.end(); ++iter)
    {
        if ((*iter)->getID() == id)
        {
            // 如果这题已经答过，扣掉分数计数
            if ((*iter)->isAnswered())
            {
                m_totalScore -= (*iter)->getScore();
                m_doneCount--;
            }
            delete* iter;         // 释放图形对象
            m_questions.erase(iter); //  erase删除迭代器指向元素
            cout << "成功删除第" << id << "题！" << endl;
            return true;
        }
    }
    cout << "没有找到该题号，删除失败！" << endl;
    return false;
}

//【修改：增加costTime参数，保存答题耗时】
void QuestionBank::answerQuestion(int id, double userPeri, double userArea, double costTime)
{
    // 遍历vector查找题号
    for (auto& p : m_questions)
    {
        if (p->getID() == id)
        {
            if (p->isAnswered())
            {
                cout << "该题已作答！" << endl;
                return;
            }
            p->setUserAnswer(userPeri, userArea);
            p->setCostTime(costTime); //记录做题耗时
            int score = p->getScore();
            m_totalScore += score;
            m_doneCount++;
            cout << "第" << id << "题作答完成，得分：" << score << "分，耗时：" << costTime << "秒" << endl;
            return;
        }
    }
    cout << "题号无效！" << endl;
}

void QuestionBank::showAllQuestions()
{
    cout << "\n===== " << m_bankName << " 总题数：" << m_questions.size() << " =====" << endl;
    for (auto& p : m_questions)
    {
        p->printQuestion();
        cout << "-------------------------" << endl;
    }
}
bool QuestionBank::showQuestion(int id)
{
    for (auto& p : m_questions)
    {
        if (p->getID() == id)
        {
            p->printQuestion();
            return true;
        }
    }
    cout << "找不到该题号！" << endl;
    return false;
}
int QuestionBank::getTotalScore() { return m_totalScore; }
double QuestionBank::getAvgScore()
{
    return m_doneCount == 0 ? 0 : (double)m_totalScore / m_doneCount;
}
int QuestionBank::getDoneCount()const { return m_doneCount; }
int QuestionBank::getQuestionCount() { return (int)m_questions.size(); }
string QuestionBank::getBankName() { return m_bankName; }
Shape* QuestionBank::getQuestionPtr(int id)
{
    for (auto& p : m_questions)
    {
        if (p->getID() == id)
        {
            return p;
        }
    }
    return nullptr;
}

//========保存全部题库到文本文件【修改：写入做题时间】========
bool QuestionBank::saveToFile(const string& fileName)
{
    ofstream ofs(fileName);
    if (!ofs.is_open())
    {
        cout << "保存失败，无法打开文件！" << endl;
        return false;
    }
    ofs << m_bankName << endl;
    ofs << m_questions.size() << endl;
    for (auto p : m_questions)
    {
        int typeId = p->getShapeTypeId();
        int id = p->getID();
        double userP, userA, costT;
        bool answered;
        p->getAnswerState(userP, userA, answered, costT);
        //增加costT输出
        ofs << typeId << " " << id << " " << userP << " " << userA << " " << answered << " " << costT << " ";
        // =========修改这里：调用getter，不再直接访问私有变量=========
        if (typeId == 0) // Square
        {
            Square* psq = dynamic_cast<Square*>(p);
            ofs << psq->getWidth() << endl;
        }
        else if (typeId == 1)//Rectangle
        {
            Rectangle* pr = dynamic_cast<Rectangle*>(p);
            ofs << pr->getWidth() << " " << pr->getHeight() << endl;
        }
        else if (typeId == 2)//Circle
        {
            Circle* pc = dynamic_cast<Circle*>(p);
            ofs << pc->getRadius() << endl;
        }
        else if (typeId == 3)//Triangle
        {
            Triangle* pt = dynamic_cast<Triangle*>(p);
            ofs << pt->getA() << " " << pt->getB() << " " << pt->getC() << endl;
        }
        else if (typeId == 4)//Trapezoid
        {
            Trapezoid* ptz = dynamic_cast<Trapezoid*>(p);
            ofs << ptz->getTop() << " " << ptz->getBottom() << " "
                << ptz->getLeft() << " " << ptz->getRight() << " "
                << ptz->getTrapHeight() << endl;
        }
    }
    ofs.close();
    return true;
}
//========从文件加载题库【修改读取做题时间】========
bool QuestionBank::loadFromFile(const string& fileName)
{
    ifstream ifs(fileName);
    if (!ifs.is_open())
    {
        cout << "该用户存档文件不存在！" << endl;
        return false;
    }
    clearAll(); //清空旧数据
    getline(ifs, m_bankName);
    int total;
    ifs >> total;
    for (int i = 0; i < total; i++)
    {
        int typeId, id;
        double userP, userA, costT;
        bool answered;
        Shape* p = nullptr;
        //多读取costT耗时
        ifs >> typeId >> id >> userP >> userA >> answered >> costT;
        if (typeId == 0)
        {
            double side;
            ifs >> side;
            p = new Square(id, side);
        }
        else if (typeId == 1)
        {
            double w, h;
            ifs >> w >> h;
            p = new Rectangle(id, w, h);
        }
        else if (typeId == 2)
        {
            double r;
            ifs >> r;
            p = new Circle(id, r);
        }
        else if (typeId == 3)
        {
            double a, b, c;
            ifs >> a >> b >> c;
            p = new Triangle(id, a, b, c);
        }
        else if (typeId == 4)
        {
            double top, bot, le, ri, ht;
            ifs >> top >> bot >> le >> ri >> ht;
            p = new Trapezoid(id, top, bot, le, ri, ht);
        }
        if (p != nullptr)
        {
            if (answered) {
                p->setUserAnswer(userP, userA);
                p->setCostTime(costT);
            }
            m_questions.push_back(p);
        }
    }
    ifs.close();
    //重新统计总分和已答题数
    m_totalScore = 0;
    m_doneCount = 0;
    for (auto p : m_questions)
    {
        if (p->isAnswered())
        {
            m_totalScore += p->getScore();
            m_doneCount++;
        }
    }
    return true;
}
//重做全部：所有题目重置答题状态，分数清零
void QuestionBank::redoAll()
{
    for (auto p : m_questions)
    {
        p->resetAnswerState();
    }
    m_totalScore = 0;
    m_doneCount = 0;
}
//只重做错题：得分等于0分的题目重置，答对的保留答题状态
void QuestionBank::redoWrongOnly()
{
    int cnt = 0;
    for (auto p : m_questions)
    {
        if (p->isAnswered() && p->getScore() == 0)
        {
            p->resetAnswerState();
            cnt++;
        }
    }
    //重新统计
    m_totalScore = 0;
    m_doneCount = 0;
    for (auto p : m_questions)
    {
        if (p->isAnswered())
        {
            m_totalScore += p->getScore();
            m_doneCount++;
        }
    }
}

//【新增统计函数实现】
//得10分才算完全正确
int QuestionBank::getCorrectCount()const
{
    int cnt = 0;
    for (auto p : m_questions) {
        if (p->isAnswered() && p->getScore() == 10) {
            cnt++;
        }
    }
    return cnt;
}
double QuestionBank::getTotalSpendTime()const
{
    double sum = 0;
    for (auto p : m_questions) {
        if (p->isAnswered()) sum += p->getCostTime();
    }
    return sum;
}
//正确率：完全正确题目 / 已经作答题目
double QuestionBank::getAccuracyRate()const
{
    if (m_doneCount == 0) return 0.0;
    return (double)getCorrectCount() / m_doneCount;
}
