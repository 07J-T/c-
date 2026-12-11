#include "Circle.h"
#include <iostream>

Circle::Circle(int id, double r)
    : Shape(id, "圆形"), m_radius(r) {
}

double Circle::calPerimeter()const
{
    return 2 * PI * m_radius;
}

double Circle::calArea()const
{
    return PI * m_radius * m_radius;
}

void Circle::printQuestion()
{
    cout << "【第" << m_id << "题 - " << m_type << "】" << endl;
    cout << "半径：" << m_radius << endl;
    if (m_answered)
    {
        cout << "你的答案：周长=" << m_userPeri << "，面积=" << m_userArea << endl;
        cout << "正确答案：周长=" << calPerimeter() << "，面积=" << calArea() << endl;
        cout << "本题得分：" << getScore() << "分" << endl;
    }
    else cout << "请计算周长和面积（π取3.1415926）" << endl;
}