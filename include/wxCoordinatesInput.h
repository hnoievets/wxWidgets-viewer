#ifndef WXCOORDINATESINPUT_H
#define WXCOORDINATESINPUT_H

#include "wxPoints.h"

#include <wx/spinctrl.h>

class wxCoordinatesInput : public wxDialog
{
    public:
        wxCoordinatesInput(wxWindow *parent, wxPoints* points);
        virtual ~wxCoordinatesInput();

    protected:

    private:

        wxPoints* m_dataCoords;
        wxTextCtrl* m_xInput1;
        wxTextCtrl* m_yInput1;
        wxTextCtrl* m_zInput1;
        wxTextCtrl* m_xInput2;
        wxTextCtrl* m_yInput2;
        wxTextCtrl* m_zInput2;
        wxSpinCtrl* m_quantityInput;

        void OnOk(wxCommandEvent& event);
};

#endif // WXCOORDINATESINPUT_H
