#include "wxPoints.h"
#include "XYZ.h"

#include <wx/file.h>
#include <wx/textfile.h>
#include <ctime>
#include <cstdlib>

#include <wx/arrimpl.cpp>
WX_DEFINE_OBJARRAY(XYZArray);

wxPoints::wxPoints() {}

wxPoints::wxPoints(const wxPoints& other): m_dataCoords(other.m_dataCoords) {}

wxPoints::~wxPoints() {}

// Метод повертає кількість точок у масиві
size_t wxPoints::count() const
{
    return m_dataCoords.GetCount();
}

// Додає точку в масив, передану як об'єкт XYZ
void wxPoints::addPoint(const XYZ& point)
{
    m_dataCoords.Add(point);
}

// Додає точку в масив, задаючи координати x, y та z
void wxPoints::addPoint(double x, double y, double z)
{
    m_dataCoords.Add(XYZ(x, y, z));
}

// Метод отримує посилання на точку за індексом
const XYZ& wxPoints::getPoint(size_t index) const
{
    if (index < m_dataCoords.GetCount()) {
        return m_dataCoords[index];  // Повертає точку, якщо індекс у межах
    }

    throw std::out_of_range("Індекс виходить за межі масиву");  // Генерує помилку, якщо індекс за межами
}

// Перевантажений оператор [] для доступу до точки за індексом
const XYZ& wxPoints::operator[](size_t index) const
{
    return getPoint(index);
}

// Очищує масив точок
void wxPoints::clear() {
    m_dataCoords.Clear();
}

// Виводить усі точки масиву на екран
void wxPoints::print() const
{
    for (size_t i = 0; i < m_dataCoords.GetCount(); ++i) {
        m_dataCoords[i].print();
    }
}

// Зберігає список точок у файл з указаною назвою.
bool wxPoints::SaveFile(const wxString& filename) const
{
    wxTempFile file(filename); // Створення тимчасового файлу.
    bool res = false;

    if (!file.IsOpened()) { // Перевірка, чи файл відкрився успішно.
        return res;
    }

    // Запис заголовків стовпців у файл.
    if (file.Write("X ") && file.Write("Y ") && file.Write("Z")) {
        for (size_t i = 0; i < count(); i++) { // Цикл по всіх точках.
            const XYZ& point = getPoint(i);

            // Запис координат точки у файл.
            res = file.Write(wxString::Format("\n%.2f ", point.x)) &&
                file.Write(wxString::Format("%.2f ", point.y)) &&
                file.Write(wxString::Format("%.2f", point.z));

            if (!res) { // Якщо запис не вдалося, завершити виконання.
                return res;
            }
        }
    }

    return file.Commit(); // Зберігає тимчасовий файл на диск.
}

// Завантажує список точок з указаного файлу.
bool wxPoints::LoadFromFile(const wxString& filename)
{
    wxTextFile file; // Об'єкт для роботи з текстовим файлом.
    bool res = false;

    if (!file.Open(filename)) { // Перевірка, чи файл відкрився успішно.
        return res;
    }

    wxString line = file.GetFirstLine(); // Зчитування першого рядка.
    wxArrayString values = wxSplit(line, ' '); // Розбиття рядка на елементи.

    // Перевірка правильності формату заголовка.
    if (values.size() == 3 && values[0] == 'X' && values[1] == 'Y' && values[2] == 'Z') {
        for (line = file.GetNextLine(); !file.Eof(); line = file.GetNextLine()) {
            values = wxSplit(line, ' '); // Розбиття рядка на елементи.

            double x, y, z;

            // Перевірка, чи всі значення є коректними числами.
            res = values.size() == 3 &&
                values[0].ToDouble(&x) &&
                values[1].ToDouble(&y) &&
                values[2].ToDouble(&z);

            if (!res) { // Якщо є помилка у форматі даних, завершити виконання.
                break;
            }

            addPoint(x, y, z); // Додавання точки до списку.
        }
    }

    file.Close(); // Закриття файлу.
    return res;
}

// Генерує список точок у заданому діапазоні координат.
void wxPoints::Generate(
    double x1, double y1, double z1,
    double x2, double y2, double z2,
    size_t quantity
) {
    std::srand(std::time(0)); // Ініціалізація генератора випадкових чисел.

    for (size_t i = 0; i < quantity; ++i) { // Генерація заданої кількості точок.
        double x = x1 + static_cast<double>(rand()) / RAND_MAX * (x2 - x1); // Випадкове значення X.
        double y = y1 + static_cast<double>(rand()) / RAND_MAX * (y2 - y1); // Випадкове значення Y.
        double z = z1 + static_cast<double>(rand()) / RAND_MAX * (z2 - z1); // Випадкове значення Z.

        addPoint(x, y, z); // Додавання точки до списку.
    }
}

