#ifndef XYZ_H
#define XYZ_H


class XYZ
{
public:
    double x, y, z;

    XYZ(double x = 0, double y = 0, double z = 0);

    ~XYZ();

    void print() const;
};

#endif // XYZ_H
