#include "XYZ.h"

#include <iostream>

XYZ::XYZ(double x, double y, double z): x(x), y(y), z(z) {}

XYZ::~XYZ(){}

void XYZ::print() const
{
    std::cout << "X: " << x << ", Y: " << y << ", Z: " << z << std::endl;
}
