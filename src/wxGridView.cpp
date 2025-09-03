#include "wxGridView.h"

// Конструктор класу wxGridView.
// Ініціалізує таблицю для відображення координат з переданого об'єкта wxPoints.
wxGridView::wxGridView(wxWindow* parent, const wxPoints* points) : wxGrid(parent, wxID_ANY)
{
    m_dataCoords = points; // Зберігає вказівник на wxPoints для доступу до координат.

    int rows = m_dataCoords->count(); // Отримання кількості точок для заповнення рядків таблиці.
    CreateGrid(rows, 3); // Створення таблиці з кількістю рядків, рівною кількості точок, і трьома колонками.

    // Встановлення підписів для колонок таблиці: X, Y, Z.
    SetColLabelValue(0, "X");
    SetColLabelValue(1, "Y");
    SetColLabelValue(2, "Z");

    // Увімкнення вертикального скролінгу та відключення редагування комірок.
    EnableScrolling(false, true);
    EnableEditing(false);

    // Заповнення таблиці значеннями координат для кожної точки.
    for (int i = 0; i < rows; i++) {
        const XYZ& point = m_dataCoords->getPoint(i); // Отримання точки за індексом.

        // Встановлення значень координат X, Y, Z у відповідних колонках.
        SetCellValue(i, 0, wxString::FromDouble(point.x));
        SetCellValue(i, 1, wxString::FromDouble(point.y));
        SetCellValue(i, 2, wxString::FromDouble(point.z));
    }
}

// Деструктор класу wxGridView.
// Звільняє ресурси таблиці при її знищенні.
wxGridView::~wxGridView()
{
    ClearGrid();
}
