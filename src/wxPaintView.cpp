#include "wxPaintView.h"

// Конструктор класу wxPaintView.
// Ініціалізує панель для відображення графічного представлення точок.
wxPaintView::wxPaintView(
     wxWindow* parent,
     const wxPoints* points
) : wxPanel(parent, wxID_ANY, wxPoint(0, 0), wxSize(200, 300))
{
    m_flDraw = false; // Початковий стан прапорця малювання - вимкнений.
    m_dataCoords = points; // Зберігає вказівник на wxPoints для доступу до координат.

    // Прив'язка обробників подій до відповідних методів.
    Connect(wxEVT_PAINT, (wxObjectEventFunction)&wxPaintView::OnPaint);
    Connect(wxEVT_SIZE, (wxObjectEventFunction)&wxPaintView::OnResize);
}

// Деструктор класу wxPaintView.
// Звільняє ресурси, пов'язані з об'єктом.
wxPaintView::~wxPaintView() {
    m_flDraw = false; // Скидання прапорця малювання.
}

// Встановлює прапорець малювання та оновлює вміст панелі.
void wxPaintView::SetDrawFlag(bool flDraw)
{
    m_flDraw = flDraw;
    Refresh(); // Перемальовує панель.
}

// Обчислює масштабовану координату X у пікселях.
int wxPaintView::GetIntXCoord(double x, double xMin, int offsetX, double scale) const
{
    return (x - xMin) * scale + offsetX;
}

// Обчислює масштабовану координату Y у пікселях.
int wxPaintView::GetIntYCoord(double y, double yMin, int offsetY, double scale, int height) const
{
     return height - ((y - yMin) * scale + offsetY);
}

// Обробник події зміни розміру.
// Оновлює вміст панелі при зміні її розміру.
void wxPaintView::OnResize(wxSizeEvent& event)
{
    Refresh();
}

// Обробник події малювання.
// Використовується для відображення точок та ліній на панелі.
void wxPaintView::OnPaint(wxPaintEvent& event)
{
    if (!m_flDraw) { // Перевірка, чи увімкнене малювання.
        return;
    }

    size_t count = m_dataCoords->count(); // Отримання кількості точок.

    if (!count) { // Якщо точок немає, вихід із методу.
        return;
    }

    wxPaintDC dc(this); // Об'єкт для малювання на панелі.
    dc.SetPen(*wxBLACK_PEN); // Встановлення чорного пера для малювання осей.

    wxRect rect = GetClientRect(); // Отримання розмірів панелі.

    const XYZ& firstPoint = m_dataCoords->getPoint(0); // Початкова точка для ініціалізації меж.

    // Ініціалізація мінімальних та максимальних значень координат.
    double xMin, xMax, yMin, yMax;
    xMin = xMax = firstPoint.x;
    yMin = yMax = firstPoint.y;

    // Обчислення меж графіка.
    for (size_t i = 1; i <= count - 1; i++) {
        const XYZ& point = m_dataCoords->getPoint(i);

        if (point.x < xMin) {
            xMin = point.x;
        }

        if (point.x > xMax) {
            xMax = point.x;
        }

        if (point.y < yMin) {
            yMin = point.y;
        }

        if (point.y > yMax) {
            yMax = point.y;
        }
    }

    // Розрахунок масштабу та відступів для графіка.
    double graphWidth = xMax - xMin;
    double graphHeight = yMax - yMin;

    double adjustedWidth = rect.width - m_border * 2;
    double adjustedHeight = rect.height - m_border * 2;

    double scaleX = adjustedWidth / graphWidth;
    double scaleY = adjustedHeight / graphHeight;

    double scale = std::min(scaleX, scaleY); // Використання мінімального масштабу для збереження пропорцій.

    // Обчислення зміщення від початкових кординат вікна.
    double offsetX = m_border + (adjustedWidth - graphWidth * scale) / 2.0;
    double offsetY = m_border + (adjustedHeight - graphHeight * scale) / 2.0;

    // Малювання осей X та Y.
    dc.DrawLine(
        wxPoint(0, GetIntYCoord(0, yMin, offsetY, scale, rect.height)),
        wxPoint(rect.width, GetIntYCoord(0, yMin, offsetY, scale, rect.height))
    );
    dc.DrawLine(
        wxPoint(GetIntXCoord(0, xMin, offsetX, scale), 0),
        wxPoint(GetIntXCoord(0, xMin, offsetX, scale), rect.height)
    );

    dc.SetPen(*wxBLUE_PEN); // Встановлення синього пера для малювання ліній між точками.

    // Малювання ліній між сусідніми точками.
    for (size_t i = 0; i < count - 1; i++) {
        const XYZ& point1 = m_dataCoords->getPoint(i);
        int scaledX1 = GetIntXCoord(point1.x, xMin, offsetX, scale);
        int scaledY1 = GetIntYCoord(point1.y, yMin, offsetY, scale, rect.height);

        const XYZ& point2 = m_dataCoords->getPoint(i + 1);
        int scaledX2 = GetIntXCoord(point2.x, xMin, offsetX, scale);
        int scaledY2 = GetIntYCoord(point2.y, yMin, offsetY, scale, rect.height);

        dc.DrawLine(wxPoint(scaledX1, scaledY1), wxPoint(scaledX2, scaledY2));
    }
}
