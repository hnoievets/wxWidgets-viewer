#ifndef WXCOORDINATESINPUTFRAME_H
#define WXCOORDINATESINPUTFRAME_H

#include <wx/frame.h>


class wxCoordinatesInputFrame : private wxFrame
{
    public:
        wxCoordinatesInputFrame(wxWindow *paternt);
        virtual ~wxCoordinatesInputFrame();

    protected:

    private:

        wxTextCtrl* m_xInput;
        wxTextCtrl* m_yInput;
        wxTextCtrl* m_zInput;
        wxSpinCtrl* m_quantityInput;
        void OnSubmit(wxCommandEvent& event);
};

#endif // WXCOORDINATESINPUTFRAME_H
