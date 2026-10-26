#include "Square.h"
#include <iostream>

Square::Square(int id, double side)
    : Rectangle(id, side, side)
{
    m_type = "正方形";
}

void Square::printQuestion()
{
    cout << "【第" << m_id << "题 - " << m_type << "】" << endl;
    cout << "边长：" << m_width << endl;
    if (m_answered)
    {
        cout << "你的答案：周长=" << m_userPeri << "，面积=" << m_userArea << endl;
        cout << "正确答案：周长=" << calPerimeter() << "，面积=" << calArea() << endl;
        cout << "本题得分：" << getScore() << "分" << endl;
    }
    else cout << "请计算周长和面积" << endl;
}
