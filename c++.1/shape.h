#pragma once
#include <string>
#include <cmath>
using namespace std;
class Shape
{
protected:
    int m_id;          // 题号
    string m_type;     // 图形类型
    double m_userPeri; // 用户输入的周长
    double m_userArea; // 用户输入的面积
    bool m_answered;   // 是否已作答
    double m_costTime; //【新增】本题做题耗时，单位秒
public:
    Shape(int id, string type);
    virtual ~Shape(); // 虚析构，保证派生类正确释放
    void setUserAnswer(double peri, double area);
    int getScore()const;   // 判分，满分10分
    int getID();
    bool isAnswered();
    string getType();

    //====【新增耗时get/set】====
    void setCostTime(double t) { m_costTime = t; }
    double getCostTime()const { return m_costTime; }

    // ==========新增：图形类型编号，存档用==========
    virtual int getShapeTypeId() const = 0;
    // 纯虚函数：派生类必须实现
    virtual double calPerimeter()const = 0;
    virtual double calArea() const = 0;
    virtual void printQuestion() = 0;

    // ========== 运算符重载，按本题得分比较 ==========
    bool operator>(const Shape& other) const
    {
        return getScore() > other.getScore();
    }
    bool operator<(const Shape& other) const
    {
        return getScore() < other.getScore();
    }
    bool operator==(const Shape& other) const
    {
        return getScore() == other.getScore();
    }
    // 新增：获取答题状态，用于存档读取
    void getAnswerState(double& outPeri, double& outArea, bool& outAnswered, double& outTime) const
    {
        outPeri = m_userPeri;
        outArea = m_userArea;
        outAnswered = m_answered;
        outTime = m_costTime;
    }
    // 重置答题状态（重做的时候调用）
    void resetAnswerState()
    {
        m_userPeri = 0;
        m_userArea = 0;
        m_answered = false;
        m_costTime = 0; //重置耗时
    }
};
