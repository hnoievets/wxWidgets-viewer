#include "wxCoordinatesInputFrame.h"

wxCoordinatesInputFrame::wxCoordinatesInputFrame(
    wxWindow *parent
) : wxFrame(parent, wxID_ANY, "Coordinates Input", wxDefaultPosition)
{
    wxPanel* panel = new wxPanel(this);

    // Створення сітки для організації елементів
    wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);

    // Поля вводу для x, y, z
    sizer->Add(new wxStaticText(panel, wxID_ANY, "Enter X coordinate (double):"), 0, wxALL, 5);
    m_xInput = new wxTextCtrl(panel, wxID_ANY);
    sizer->Add(m_xInput, 0, wxALL | wxEXPAND, 5);

    sizer->Add(new wxStaticText(panel, wxID_ANY, "Enter Y coordinate (double):"), 0, wxALL, 5);
    m_yInput = new wxTextCtrl(panel, wxID_ANY);
    sizer->Add(m_yInput, 0, wxALL | wxEXPAND, 5);

    sizer->Add(new wxStaticText(panel, wxID_ANY, "Enter Z coordinate (double):"), 0, wxALL, 5);
    m_zInput = new wxTextCtrl(panel, wxID_ANY);
    sizer->Add(m_zInput, 0, wxALL | wxEXPAND, 5);

    // Поле для невід'ємного цілого числа
    sizer->Add(new wxStaticText(panel, wxID_ANY, "Enter quantity:"), 0, wxALL, 5);
    m_quantityInput = new wxSpinCtrl(panel, wxID_ANY);
    m_quantityInput->SetRange(0, 1000);  // Діапазон для прикладу
    sizer->Add(m_quantityInput, 0, wxALL | wxEXPAND, 5);

    // Кнопка для підтвердження
    wxButton* submitButton = new wxButton(panel, wxID_ANY, "Submit");
    sizer->Add(submitButton, 0, wxALL | wxALIGN_CENTER, 10);

    // Прив'язка обробника події
    submitButton->Bind(wxEVT_BUTTON, &CoordinateInputFrame::OnSubmit, this);

    panel->SetSizer(sizer);
}

wxCoordinatesInputFrame::~wxCoordinatesInputFrame() {}

void wxCoordinatesInputFrame::OnSubmit(wxCommandEvent& event) {
    double x, y, z;
    long quantity;

    // Спроба зчитати значення
    if (!m_xInput->GetValue().ToDouble(&x) || !m_yInput->GetValue().ToDouble(&y) || !m_zInput->GetValue().ToDouble(&z)) {
        wxMessageBox("Please enter valid double values for coordinates.", "Error", wxICON_ERROR);
        return;
    }

    if (!m_quantityInput->GetValue().ToLong(&quantity) || quantity < 0) {
        wxMessageBox("Please enter a non-negative integer.", "Error", wxICON_ERROR);
        return;
    }

    // Виведення введених значень
    wxString message = wxString::Format("Coordinates:\nX: %.2f\nY: %.2f\nZ: %.2f\nInteger: %ld", x, y, z, quantity);
    wxMessageBox(message, "Input Data", wxICON_INFORMATION);
}
