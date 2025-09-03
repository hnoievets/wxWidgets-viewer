/***************************************************************
 * Name:      ViewerMain.cpp
 * Purpose:   Code for Application Frame
 * Author:    Oleh Hnoievets ()
 * Created:   2024-12-07
 * Copyright: Oleh Hnoievets ()
 * License:
 **************************************************************/

#include "wx_pch.h"
#include "ViewerMain.h"
#include <wx/msgdlg.h>
#include <wx/dcclient.h>
#include <wx/dcmemory.h>
#include <wx/bitmap.h>

//(*InternalHeaders(ViewerFrame)
#include <wx/intl.h>
#include <wx/string.h>
//*)

#include "wxCoordinatesInput.h"

//helper functions
enum wxbuildinfoformat {
    short_f, long_f };

wxString wxbuildinfo(wxbuildinfoformat format)
{
    wxString wxbuild(wxVERSION_STRING);

    if (format == long_f )
    {
#if defined(__WXMSW__)
        wxbuild << _T("-Windows");
#elif defined(__UNIX__)
        wxbuild << _T("-Linux");
#endif

#if wxUSE_UNICODE
        wxbuild << _T("-Unicode build");
#else
        wxbuild << _T("-ANSI build");
#endif // wxUSE_UNICODE
    }

    return wxbuild;
}

//(*IdInit(ViewerFrame)
const long ViewerFrame::ID_MenuOpen = wxNewId();
const long ViewerFrame::ID_MenuSaveAs = wxNewId();
const long ViewerFrame::idMenuClose = wxNewId();
const long ViewerFrame::idMenuExport = wxNewId();
const long ViewerFrame::idMenuExit = wxNewId();
const long ViewerFrame::idMenuTableData = wxNewId();
const long ViewerFrame::idMenuGraphicData = wxNewId();
const long ViewerFrame::idMenuGenerateData = wxNewId();
const long ViewerFrame::idMenuAbout = wxNewId();
const long ViewerFrame::ID_STATUSBAR1 = wxNewId();
//*)

BEGIN_EVENT_TABLE(ViewerFrame,wxFrame)
    //(*EventTable(ViewerFrame)
    //*)
END_EVENT_TABLE()

ViewerFrame::ViewerFrame(wxWindow* parent,wxWindowID id)
{
    //(*Initialize(ViewerFrame)
    wxMenu* Menu1;
    wxMenu* Menu2;
    wxMenuBar* MenuBar1;
    wxMenuItem* MenuItem2;
    wxMenuItem* MenuItemExit;

    Create(parent, wxID_ANY, _("Data Viewer"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_FRAME_STYLE, _T("wxID_ANY"));
    SetClientSize(wxSize(700,500));
    MenuBar1 = new wxMenuBar();
    Menu1 = new wxMenu();
    Open = new wxMenuItem(Menu1, ID_MenuOpen, _("Open...\tCtrl-O"), wxEmptyString, wxITEM_NORMAL);
    Menu1->Append(Open);
    SaveAs = new wxMenuItem(Menu1, ID_MenuSaveAs, _("Save as...\tCtrl-S"), wxEmptyString, wxITEM_NORMAL);
    Menu1->Append(SaveAs);
    MenuItemClose = new wxMenuItem(Menu1, idMenuClose, _("Close"), wxEmptyString, wxITEM_NORMAL);
    Menu1->Append(MenuItemClose);
    Menu1->AppendSeparator();
    MenuExport = new wxMenuItem(Menu1, idMenuExport, _("Export..."), wxEmptyString, wxITEM_NORMAL);
    Menu1->Append(MenuExport);
    Menu1->AppendSeparator();
    MenuItemExit = new wxMenuItem(Menu1, idMenuExit, _("Exit\tAlt-F4"), _("Quit the application"), wxITEM_NORMAL);
    Menu1->Append(MenuItemExit);
    MenuBar1->Append(Menu1, _("&File"));
    Menu3 = new wxMenu();
    MenuTableData = new wxMenuItem(Menu3, idMenuTableData, _("Table Data"), _("Show grid"), wxITEM_NORMAL);
    Menu3->Append(MenuTableData);
    MenuGraphicData = new wxMenuItem(Menu3, idMenuGraphicData, _("Graphic Data"), _("Show graphic"), wxITEM_NORMAL);
    Menu3->Append(MenuGraphicData);
    MenuBar1->Append(Menu3, _("View"));
    Menu4 = new wxMenu();
    MenuGenerateData = new wxMenuItem(Menu4, idMenuGenerateData, _("Generate Data..."), wxEmptyString, wxITEM_NORMAL);
    Menu4->Append(MenuGenerateData);
    MenuBar1->Append(Menu4, _("Processing"));
    Menu2 = new wxMenu();
    MenuItem2 = new wxMenuItem(Menu2, idMenuAbout, _("About\tF1"), _("Show info about this application"), wxITEM_NORMAL);
    Menu2->Append(MenuItem2);
    MenuBar1->Append(Menu2, _("Help"));
    SetMenuBar(MenuBar1);
    StatusBar1 = new wxStatusBar(this, ID_STATUSBAR1, 0, _T("ID_STATUSBAR1"));
    int __wxStatusBarWidths_1[1] = { -1 };
    int __wxStatusBarStyles_1[1] = { wxSB_NORMAL };
    StatusBar1->SetFieldsCount(1,__wxStatusBarWidths_1);
    StatusBar1->SetStatusStyles(1,__wxStatusBarStyles_1);
    SetStatusBar(StatusBar1);
    Center();

    Connect(ID_MenuOpen,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&ViewerFrame::OnOpenSelected);
    Connect(ID_MenuSaveAs,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&ViewerFrame::OnSaveAsSelected);
    Connect(idMenuClose,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&ViewerFrame::OnMenuItemCloseSelected);
    Connect(idMenuExport,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&ViewerFrame::OnMenuExportSelected);
    Connect(idMenuExit,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&ViewerFrame::OnQuit);
    Connect(idMenuTableData,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&ViewerFrame::OnMenuTableDataSelected);
    Connect(idMenuGraphicData,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&ViewerFrame::OnMenuGraphicDataSelected);
    Connect(idMenuGenerateData,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&ViewerFrame::OnMenuGenerateDataSelected);
    Connect(idMenuAbout,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&ViewerFrame::OnAbout);
    Connect(wxID_ANY,wxEVT_CLOSE_WINDOW,(wxObjectEventFunction)&ViewerFrame::OnClose);
    //*)

    m_paintView = nullptr;
    m_gridView = nullptr;
    m_dataCoords = new wxPoints();
    m_projectPath = "";
    m_isModified = false;
}

// Очещення даних проєкту
void ViewerFrame::Clear()
{
    DestroyView(ID_GRAPHICS);
    DestroyView(ID_GRID);
    m_projectPath = "";
    m_isModified = false;

    m_dataCoords->clear();
}

ViewerFrame::~ViewerFrame()
{
    Clear();

    //(*Destroy(ViewerFrame)
    //*)
}

// Створює графічний або табличний вигляд в залежності від ідентифікатора
void ViewerFrame::CreateView(int id_view)
{
    switch (id_view) {
        case ID_GRAPHICS:
            // Створення графічного виду
            m_paintView = new wxPaintView(this, m_dataCoords);
            m_paintView->SetDrawFlag(true); // Увімкнення режиму малювання
            break;

        case ID_GRID:
            // Створення табличного виду
            m_gridView = new wxGridView(this, m_dataCoords);
            break;
    }

    PostSizeEvent(); // Оновлення розміру вікна
}

// Знищує графічний або табличний вигляд в залежності від ідентифікатора
void ViewerFrame::DestroyView(int id_view)
{
    switch (id_view) {
        case ID_GRAPHICS:
            if (m_paintView != nullptr) {
                // Знищення графічного виду та звільнення пам'яті
                if (m_paintView->Destroy()) {
                    m_paintView = nullptr;
                }
            }
            break;

        case ID_GRID:
            if (m_gridView != nullptr) {
                // Знищення табличного виду та звільнення пам'яті
                if (m_gridView->Destroy()) {
                    m_gridView = nullptr;
                }
            }
            break;
    }
}

// Обробляє подію завершення роботи програми
void ViewerFrame::OnQuit(wxCommandEvent& event)
{
    Close(); // Закриття вікна
}

// Відображає інформацію "Про програму"
void ViewerFrame::OnAbout(wxCommandEvent& event)
{
    wxString msg = wxbuildinfo(long_f); // Отримання інформації про збірку
    wxMessageBox(msg, _("Welcome to...")); // Відображення повідомлення
}

// Відкриває вибраний файл
void ViewerFrame::OnOpenSelected(wxCommandEvent& event)
{
    if (!CloseProject()) {
        return; // Якщо закриття проєкту скасовано, вихід із функції
    }

    wxFileDialog openFileDialog(
        this,
        "Choose a file to open...", "", "",
        "(*.dat)|*.dat",
        wxFD_OPEN | wxFD_FILE_MUST_EXIST
    );

    if (openFileDialog.ShowModal() == wxID_CANCEL) {
        return; // Скасування вибору файлу
    }

    wxString path = openFileDialog.GetPath();

    if (!m_dataCoords->LoadFromFile(path)) {
        // Якщо файл не вдалося відкрити
        wxMessageBox(_("Couldn't open the file"), "ERROR", wxOK | wxICON_ERROR, this);
        return;
    }

    if (m_gridView == nullptr && m_paintView == nullptr) {
        CreateView(ID_GRID); // Створення табличного вигляду за замовчуванням
    }

    m_projectPath = path; // Збереження шляху до проєкту

    PostSizeEvent(); // Оновлення розміру вікна
    SetTitle(wxString::Format("%s (%s)", GetTitle(), path)); // Оновлення заголовка вікна
}

// Зберігає проєкт у вибраний файл
bool ViewerFrame::SaveProjectaAs()
{
    wxFileDialog saveFileDialog(
        this,
        "Choose a file to save...", "", "",
        "(*.dat)|*.dat",
        wxFD_SAVE | wxFD_OVERWRITE_PROMPT
    );

    if (saveFileDialog.ShowModal() == wxID_CANCEL) {
        return false; // Скасування вибору файлу
    }

    wxString path = saveFileDialog.GetPath();

    if (!m_dataCoords->SaveFile(path)) {
        // Якщо файл не вдалося зберегти
        wxMessageBox(_("Couldn't save the file"), "ERROR", wxOK | wxICON_ERROR, this);
        return false;
    }

    m_projectPath = path;
    m_isModified = false;
    SetTitle(wxString::Format("%s (%s)", INITIAL_TITLE, path));

    return true;
}

// Обробляє подію "Зберегти як..."
void ViewerFrame::OnSaveAsSelected(wxCommandEvent& event)
{
    SaveProjectaAs();
}

// Закриває поточний проєкт із можливістю збереження змін
bool ViewerFrame::CloseProject()
{
    if (m_isModified) {
        int response = wxMessageBox(
            "Do you want to save changes before close?",
            "Confirm Exit",
            wxYES_NO | wxCANCEL | wxICON_QUESTION
        );

        if (response == wxCANCEL) {
            return false; // Скасування закриття
        }

        if (response == wxYES) {
            if (m_projectPath != "") {
                if (!m_dataCoords->SaveFile(m_projectPath)) {
                    wxMessageBox(_("Couldn't save the file"), "ERROR", wxOK | wxICON_ERROR, this);
                    return false;
                }
            } else {
                if (!SaveProjectaAs()) {
                    return false;
                }
            }
        }
    }

    SetTitle(INITIAL_TITLE); // Скидання заголовка вікна
    Clear(); // Очищення проєкту

    return true;
}

// Обробляє закриття меню "Закрити"
void ViewerFrame::OnMenuItemCloseSelected(wxCommandEvent& event)
{
    CloseProject();
}

// Експорт графіка у формат BMP
void ViewerFrame::OnMenuExportSelected(wxCommandEvent& event)
{
    if (m_paintView == nullptr) {
        wxMessageBox("No graphic to export!");
        return;
    }

    int width = m_paintView->GetSize().GetWidth();
    int height = m_paintView->GetSize().GetHeight();

    // Створення wxBitmap для збереження вмісту
    wxBitmap bitmap(width, height, 24);

    // Використання wxMemoryDC для запису в wxBitmap
    wxMemoryDC memDC(bitmap);

    // Використання wxClientDC для копіювання вмісту панелі
    wxClientDC clientDC(m_paintView);
    memDC.Blit(0, 0, width, height, &clientDC, 0, 0);

    wxFileDialog saveImgDialog(
        this,
        "Choose a file to save...", "", "",
        "(*.bmp)|*.bmp",
        wxFD_SAVE | wxFD_OVERWRITE_PROMPT
    );

    if (saveImgDialog.ShowModal() == wxID_CANCEL){
        return;
    }

    // Збереження wxBitmap у файл BMP
    if (!bitmap.SaveFile(saveImgDialog.GetPath(), wxBITMAP_TYPE_BMP)) {
        wxMessageBox(_("Failed to export"), "ERROR", wxOK | wxICON_ERROR, this);
    }
}

// Обробляє подію переходу до табличного вигляду
void ViewerFrame::OnMenuTableDataSelected(wxCommandEvent& event)
{
    if (m_gridView == nullptr) {
        DestroyView(ID_GRAPHICS); // Знищення графічного виду, якщо він існує
        CreateView(ID_GRID); // Створення табличного вигляду
    }
}

// Обробляє подію переходу до графічного вигляду
void ViewerFrame::OnMenuGraphicDataSelected(wxCommandEvent& event)
{
    if (m_paintView == nullptr) {
        DestroyView(ID_GRID); // Знищення табличного виду, якщо він існує
        CreateView(ID_GRAPHICS); // Створення графічного вигляду
    }
}

// Обробляє подію генерації нових даних
void ViewerFrame::OnMenuGenerateDataSelected(wxCommandEvent& event)
{
    wxCoordinatesInput dialog(this, m_dataCoords); // Відображає діалог введення координат

    if (dialog.ShowModal() == wxID_OK) {
        DestroyView(ID_GRAPHICS); // Знищення графічного виду
        DestroyView(ID_GRID); // Знищення табличного виду

        CreateView(ID_GRID); // Створення табличного виду
        m_isModified = true; // Позначення проєкту як зміненого
    }

    dialog.Destroy(); // Знищення діалогового вікна після використання
}

// Обробляє подію закриття програми
void ViewerFrame::OnClose(wxCloseEvent& event)
{
    if (CloseProject()) { // Перевірка, чи можна закрити проєкт
        Destroy(); // Знищення головного вікна
    }
}

