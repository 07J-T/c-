#pragma once
#include "Shape.h"

class Circle : public Shape
{
private:
    double m_radius;
    const double PI = 3.1415926;

public:
    Circle(int id, double r);

    virtual double calPerimeter() override;
    virtual double calArea() override;
    virtual void printQuestion() override;
};

