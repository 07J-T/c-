#pragma once
#include "Shape.h"

class Trapezoid : public Shape
{
private:
    double m_top, m_bottom, m_left, m_right, m_height;

public:
    Trapezoid(int id, double top, double bottom, double left, double right, double h);

    virtual double calPerimeter() override;
    virtual double calArea() override;
    virtual void printQuestion() override;
};

