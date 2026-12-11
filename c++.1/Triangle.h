#pragma once
#include "Shape.h"
class Triangle : public Shape
{
private:
    double m_a, m_b, m_c;
    bool isValid()const;
public:
    Triangle(int id, double a, double b, double c);
    virtual double calPerimeter()const override;
    virtual double calArea()const override; // 海伦公式
    virtual void printQuestion() override;
    virtual int getShapeTypeId() const override { return 3; }

    //====新增getter====
    double getA() const { return m_a; }
    double getB() const { return m_b; }
    double getC() const { return m_c; }
};
