#pragma once
#include "Shape.h"
class Trapezoid : public Shape
{
private:
    double m_top, m_bottom, m_left, m_right, m_height;
public:
    Trapezoid(int id, double top, double bottom, double left, double right, double h);
    virtual double calPerimeter()const override;
    virtual double calArea()const override;
    virtual void printQuestion() override;
    virtual int getShapeTypeId() const override { return 4; }

    //====ÐÂÔögetter====
    double getTop() const { return m_top; }
    double getBottom() const { return m_bottom; }
    double getLeft() const { return m_left; }
    double getRight() const { return m_right; }
    double getTrapHeight() const { return m_height; }
};
