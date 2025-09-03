#ifndef WXPOINTS_H
#define WXPOINTS_H

#include "XYZ.h"

class wxPoints;

WX_DECLARE_OBJARRAY(XYZ, XYZArray);

class wxPoints
{
    public:
        wxPoints();
        virtual ~wxPoints();
        wxPoints(const wxPoints& other);
        size_t count() const;
        void addPoint(const XYZ& point);
        void addPoint(double x, double y, double z);
        const XYZ& getPoint(size_t index) const;
        const XYZ& operator[](size_t index) const;
        void clear();
        void print() const;
        bool SaveFile(const wxString& filename) const;
        bool LoadFromFile(const wxString& filename);
        void Generate(
            double x1, double y1, double z1,
            double x2, double y2, double z2,
            size_t quantity
        );

    protected:

    private:
        XYZArray m_dataCoords;
};

#endif // WXPOINTS_H
