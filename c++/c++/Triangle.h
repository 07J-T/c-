#pragma once
#include "Shape.h"

class Triangle : public Shape
{
private:
    double m_a, m_b, m_c;
    bool isValid();

public:
    Triangle(int id, double a, double b, double c);

    virtual double calPerimeter() override;
    virtual double calArea() override; // º£Â×¹«Ê½
    virtual void printQuestion() override;
};

