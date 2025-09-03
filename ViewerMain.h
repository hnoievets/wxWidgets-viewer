/***************************************************************
 * Name:      ViewerMain.h
 * Purpose:   Defines Application Frame
 * Author:    Oleh Hnoievets ()
 * Created:   2024-12-07
 * Copyright: Oleh Hnoievets ()
 * License:
 **************************************************************/

#ifndef VIEWERMAIN_H
#define VIEWERMAIN_H

//(*Headers(ViewerFrame)
#include <wx/frame.h>
#include <wx/menu.h>
#include <wx/statusbr.h>
//*)

#include "wxPoints.h"
#include "wxPaintView.h"
#include "wxGridView.h"

#define ID_GRAPHICS 1 // Ідентифікатор графічного представлення
#define ID_GRID 2 // Ідентифікатор табличного представлення
#define INITIAL_TITLE "Data Viewer" // Заголовок головного вікна

class ViewerFrame: public wxFrame
{
    public:

        ViewerFrame(wxWindow* parent,wxWindowID id = -1);
        virtual ~ViewerFrame();

    private:

        wxPaintView* m_paintView;
        wxGridView* m_gridView;
        wxPoints* m_dataCoords;
        bool m_isModified; // Пррапор змінення координат
        wxString m_projectPath; // Шляї до файлу проєкту
        void CreateView(int id_view); // Створення представлення
        void DestroyView(int id_view); // Знищення представлення
        void Clear(); // Очищення даних проєкта
        bool SaveProjectaAs(); // Збереження проєкту
        bool CloseProject(); // Закриття проєкту

        //(*Handlers(ViewerFrame)
        void OnQuit(wxCommandEvent& event);
        void OnAbout(wxCommandEvent& event);
        void OnSaveAsSelected(wxCommandEvent& event);
        void OnMenuItemCloseSelected(wxCommandEvent& event);
        void OnMenuExportSelected(wxCommandEvent& event);
        void OnMenuTableDataSelected(wxCommandEvent& event);
        void OnMenuGraphicDataSelected(wxCommandEvent& event);
        void OnMenuGenerateDataSelected(wxCommandEvent& event);
        void OnOpenSelected(wxCommandEvent& event);
        void OnClose(wxCloseEvent& event);
        //*)

        //(*Identifiers(ViewerFrame)
        static const long ID_MenuOpen;
        static const long ID_MenuSaveAs;
        static const long idMenuClose;
        static const long idMenuExport;
        static const long idMenuExit;
        static const long idMenuTableData;
        static const long idMenuGraphicData;
        static const long idMenuGenerateData;
        static const long idMenuAbout;
        static const long ID_STATUSBAR1;
        //*)

        //(*Declarations(ViewerFrame)
        wxMenu* Menu3;
        wxMenu* Menu4;
        wxMenuItem* MenuExport;
        wxMenuItem* MenuGenerateData;
        wxMenuItem* MenuGraphicData;
        wxMenuItem* MenuItemClose;
        wxMenuItem* MenuTableData;
        wxMenuItem* Open;
        wxMenuItem* SaveAs;
        wxStatusBar* StatusBar1;
        //*)

        DECLARE_EVENT_TABLE()
};

#endif // VIEWERMAIN_H
