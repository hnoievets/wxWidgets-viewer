#include "wxCoordinatesInput.h"

// Конструктор класу wxCoordinatesInput.
// Ініціалізує діалогове вікно для вводу координат і налаштовує елементи управління.
wxCoordinatesInput::wxCoordinatesInput(
   wxWindow* parent,
   wxPoints* points
) : wxDialog(parent, wxID_ANY, _("Input Coordinates"), wxDefaultPosition, wxSize(700, 200))
{
    m_dataCoords = points; // Зберігає вказівник на wxPoints для подальшого використання.

    // Створення горизонтального сіткового органайзера для полів вводу координат X1, Y1, Z1.
    wxBoxSizer* sizer1 = new wxBoxSizer(wxHORIZONTAL);

    // Додавання поля вводу для координати X1.
    sizer1->Add(new wxStaticText(this, wxID_ANY, "Enter X1 coordinate:", wxDefaultPosition), 0);
    m_xInput1 = new wxTextCtrl(this, wxID_ANY); // Поле тексту для X1.
    sizer1->Add(m_xInput1, 0);

    // Додавання поля вводу для координати Y1.
    sizer1->Add(new wxStaticText(this, wxID_ANY, "Enter Y1 coordinate:", wxDefaultPosition));
    m_yInput1 = new wxTextCtrl(this, wxID_ANY); // Поле тексту для Y1.
    sizer1->Add(m_yInput1, 0);

    // Додавання поля вводу для координати Z1.
    sizer1->Add(new wxStaticText(this, wxID_ANY, "Enter Z2 coordinate:", wxDefaultPosition), 0);
    m_zInput1 = new wxTextCtrl(this, wxID_ANY); // Поле тексту для Z1.
    sizer1->Add(m_zInput1, 0);

    // Створення другого горизонтального органайзера для полів вводу координат X2, Y2, Z2.
    wxBoxSizer* sizer2 = new wxBoxSizer(wxHORIZONTAL);

    // Додавання поля вводу для координати X2.
    sizer2->Add(new wxStaticText(this, wxID_ANY, "Enter X2 coordinate:", wxDefaultPosition), 0, wxALL | wxALIGN_CENTER);
    m_xInput2 = new wxTextCtrl(this, wxID_ANY); // Поле тексту для X2.
    sizer2->Add(m_xInput2, 0, wxALL | wxALIGN_CENTER);

    // Додавання поля вводу для координати Y2.
    sizer2->Add(new wxStaticText(this, wxID_ANY, "Enter Y2 coordinate:", wxDefaultPosition), 0, wxALL | wxALIGN_CENTER);
    m_yInput2 = new wxTextCtrl(this, wxID_ANY); // Поле тексту для Y2.
    sizer2->Add(m_yInput2, 0, wxALL | wxALIGN_CENTER);

    // Додавання поля вводу для координати Z2.
    sizer2->Add(new wxStaticText(this, wxID_ANY, "Enter Z2 coordinate:", wxDefaultPosition), 0, wxALL | wxALIGN_CENTER);
    m_zInput2 = new wxTextCtrl(this, wxID_ANY); // Поле тексту для Z2.
    sizer2->Add(m_zInput2, 0, wxALL | wxALIGN_CENTER);

    // Створення головного вертикального органайзера для розміщення всіх елементів управління.
    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);

    mainSizer->Add(sizer1); // Додавання першого горизонтального органайзера.
    mainSizer->Add(sizer2); // Додавання другого горизонтального органайзера.

    // Додавання елемента для вводу кількості (невід'ємне ціле число).
    mainSizer->Add(new wxStaticText(this, wxID_ANY, "Enter quantity:", wxDefaultPosition), 0);
    m_quantityInput = new wxSpinCtrl(this, wxID_ANY); // Поле для введення кількості.
    m_quantityInput->SetMin(1); // Встановлення мінімального значення.
    m_quantityInput->SetRange(0, 1000); // Встановлення діапазону значень.
    mainSizer->Add(m_quantityInput, 0);

    // Додавання кнопки підтвердження.
    wxButton* button = new wxButton(this, wxID_ANY, "OK");
    mainSizer->Add(button, 0, wxALL | wxALIGN_CENTER, 10);

    // Прив'язка обробника події до кнопки.
    button->Bind(wxEVT_BUTTON, &wxCoordinatesInput::OnOk, this);

    SetSizer(mainSizer); // Встановлення головного органайзера для діалогу.
    Center(); // Центрування вікна діалогу.
}

// Деструктор класу wxCoordinatesInput.
wxCoordinatesInput::~wxCoordinatesInput() {}

// Обробник події для натискання кнопки OK.
void wxCoordinatesInput::OnOk(wxCommandEvent& event)
{
    double x1, y1, z1, x2, y2, z2; // Змінні для збереження координат.
    size_t quantity = m_quantityInput->GetValue(); // Отримання значення кількості.

    // Перевірка валідності введених значень координат.
    if (
        !m_xInput1->GetValue().ToDouble(&x1) || !m_yInput1->GetValue().ToDouble(&y1) || !m_zInput1->GetValue().ToDouble(&z1) ||
        !m_xInput2->GetValue().ToDouble(&x2) || !m_yInput2->GetValue().ToDouble(&y2) || !m_zInput2->GetValue().ToDouble(&z2)
    ) {
        wxMessageBox("Please enter valid double values for coordinates.", "Error", wxICON_ERROR);
        return;
    }

    // Перевірка значення кількості на більше нуля.
    if (quantity < 1) {
        wxMessageBox("Quantity must be greater than 0.", "Error", wxICON_ERROR);
        return;
    }

    // Додавання першої точки до колекції.
    m_dataCoords->addPoint(XYZ(x1, y1, z1));
    // Генерація точок між введеними координатами.
    m_dataCoords->Generate(x1, y1, z1, x2, y2, z2, quantity);
    // Додавання останньої точки до колекції.
    m_dataCoords->addPoint(XYZ(x2, y2, z2));

    EndModal(wxID_OK); // Завершення діалогу з поверненням коду OK.
}

