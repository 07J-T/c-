#pragma once
#include <string>
using namespace std;
class Shape
{
protected:
    int m_id;          // 题号
    string m_type;     // 图形类型
    double m_userPeri; // 用户输入的周长
    double m_userArea; // 用户输入的面积
    bool m_answered;   // 是否已作答

public:
    Shape(int id, string type);
    virtual ~Shape(); // 虚析构，保证派生类正确释放
    void setUserAnswer(double peri, double area);
    int getScore();   // 判分，满分10分
    int getID();
    bool isAnswered();
    string getType();
    // 纯虚函数：派生类必须实现
    virtual double calPerimeter() = 0;
    virtual double calArea() = 0;
    virtual void printQuestion() = 0;
};