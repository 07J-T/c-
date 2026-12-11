#include "Trapezoid.h"
#include <iostream>

Trapezoid::Trapezoid(int id, double top, double bottom, double left, double right, double h)
    : Shape(id, "梯形"), m_top(top), m_bottom(bottom), m_left(left), m_right(right), m_height(h) {
}

double Trapezoid::calPerimeter()const
{
    return m_top + m_bottom + m_left + m_right;
}

double Trapezoid::calArea()const
{
    return (m_top + m_bottom) * m_height / 2.0;
}

void Trapezoid::printQuestion()
{
    cout << "【第" << m_id << "题 - " << m_type << "】" << endl;
    cout << "上底：" << m_top << "，下底：" << m_bottom
        << "，左腰：" << m_left << "，右腰：" << m_right
        << "，高：" << m_height << endl;
    if (m_answered)
    {
        cout << "你的答案：周长=" << m_userPeri << "，面积=" << m_userArea << endl;
        cout << "正确答案：周长=" << calPerimeter() << "，面积=" << calArea() << endl;
        cout << "本题得分：" << getScore() << "分" << endl;
    }
    else cout << "请计算周长和面积" << endl;
}