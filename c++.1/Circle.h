#pragma once
#include "Shape.h"
class Circle : public Shape
{
private:
    double m_radius;
    const double PI = 3.1415926;
public:
    Circle(int id, double r);
    virtual double calPerimeter()const override;
    virtual double calArea()const override;
    virtual void printQuestion() override;
    virtual int getShapeTypeId() const override { return 2; }

    //====ÐÂÔögetter====
    double getRadius() const { return m_radius; }
};
