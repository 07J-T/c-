#pragma once
#include "Rectangle.h"
class Square : public Rectangle
{
public:
    Square(int id, double side);
    virtual void printQuestion() override;
    virtual int getShapeTypeId() const override { return 0; }
    //Square继承Rectangle，直接复用getWidth()，不需要新增变量
};

