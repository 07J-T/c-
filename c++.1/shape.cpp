#include "shape.h"
#include <iostream>
#include <cmath>
Shape::Shape(int id, string type)
    : m_id(id), m_type(type), m_userPeri(0), m_userArea(0), m_answered(false), m_costTime(0) {
}
Shape::~Shape() {}
void Shape::setUserAnswer(double peri, double area)
{
    m_userPeri = peri;
    m_userArea = area;
    m_answered = true;
}
int Shape::getScore()const
{
    if (!m_answered) return 0;
    double realPeri = calPerimeter();
    double realArea = calArea();
    // 浮点数允许微小误差
    bool periRight = fabs(realPeri - m_userPeri) < 1e-6;
    bool areaRight = fabs(realArea - m_userArea) < 1e-6;
    if (periRight && areaRight) return 10;
    else if (periRight || areaRight) return 5;
    else return 0;
}
int Shape::getID() { return m_id; }
bool Shape::isAnswered() { return m_answered; }
string Shape::getType() { return m_type; }
