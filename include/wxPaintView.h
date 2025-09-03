#ifndef WXPAINTVIEW_H
#define WXPAINTVIEW_H

#include "wxPoints.h"


class wxPaintView : public wxPanel
{
    public:
        wxPaintView(wxWindow *paternt, const wxPoints *points);
        virtual ~wxPaintView();
        void OnPaint(wxPaintEvent& event); // Обробник події малювання панелі
        void OnResize(wxSizeEvent& event); // Обробник події зміни розміру екрану
        void SetDrawFlag(bool flDraw); // Змінення флагу малювання

    protected:

    private:
        bool m_flDraw;
        int m_border = 5; // Відступ від країв вікна
        const wxPoints* m_dataCoords;
        // Метод переробки координати Х для коректного відображення
        int GetIntXCoord(double x, double xMin, int offsetX, double scale) const;
        // Метод переробки координати Y для коректного відображення
        int GetIntYCoord(double y, double yMin, int offsetY, double scale, int height) const;
};

#endif // WXPAINTVIEW_H
