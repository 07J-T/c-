#include "Triangle.h"
#include <iostream>
#include <cmath>

Triangle::Triangle(int id, double a, double b, double c)
    : Shape(id, "三角形"), m_a(a), m_b(b), m_c(c) {
}

bool Triangle::isValid()const
{
    return (m_a + m_b > m_c) && (m_a + m_c > m_b) && (m_b + m_c > m_a);
}

double Triangle::calPerimeter()const
{
    return m_a + m_b + m_c;
}

double Triangle::calArea()const
{
    if (!isValid()) return 0;
    double p = calPerimeter() / 2.0;
    return sqrt(p * (p - m_a) * (p - m_b) * (p - m_c));
}

void Triangle::printQuestion()
{
    cout << "【第" << m_id << "题 - " << m_type << "】" << endl;
    cout << "三边长：" << m_a << ", " << m_b << ", " << m_c << endl;
    if (m_answered)
    {
        cout << "你的答案：周长=" << m_userPeri << "，面积=" << m_userArea << endl;
        cout << "正确答案：周长=" << calPerimeter() << "，面积=" << calArea() << endl;
        cout << "本题得分：" << getScore() << "分" << endl;
    }
    else cout << "请计算周长和面积" << endl;
}