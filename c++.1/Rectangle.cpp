#include "Rectangle.h"
#include <iostream>

Rectangle::Rectangle(int id, double w, double h)
    : Shape(id, "长方形"), m_width(w), m_height(h) {
}

double Rectangle::calPerimeter()const
{
    return 2 * (m_width + m_height);
}

double Rectangle::calArea()const
{
    return m_width * m_height;
}

void Rectangle::printQuestion()
{
    cout << "【第" << m_id << "题 - " << m_type << "】" << endl;
    cout << "长：" << m_width << "，宽：" << m_height << endl;
    if (m_answered)
    {
        cout << "你的答案：周长=" << m_userPeri << "，面积=" << m_userArea << endl;
        cout << "正确答案：周长=" << calPerimeter() << "，面积=" << calArea() << endl;
        cout << "本题得分：" << getScore() << "分" << endl;
    }
    else cout << "请计算周长和面积" << endl;
}