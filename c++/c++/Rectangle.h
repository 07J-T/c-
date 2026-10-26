#pragma once
#include "Shape.h"

class Rectangle : public Shape
{
protected:
    double m_width;
    double m_height;

public:
    Rectangle(int id, double w, double h);

    virtual double calPerimeter() override;
    virtual double calArea() override;
    virtual void printQuestion() override;
};
