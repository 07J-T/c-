#pragma once
#include "Rectangle.h"

class Square : public Rectangle
{
public:
    Square(int id, double side);
    virtual void printQuestion() override;
};
