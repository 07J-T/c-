#pragma once
#include "Shape.h"
class Rectangle : public Shape
{
protected:
    double m_width;
    double m_height;
public:
    Rectangle(int id, double w, double h);
    virtual double calPerimeter()const override;
    virtual double calArea()const override;
    virtual void printQuestion() override;
    virtual int getShapeTypeId() const override { return 1; }

    //====新增只读getter，用于存档读取，不改原有逻辑====
    double getWidth() const { return m_width; }
    double getHeight() const { return m_height; }
};
