/***************************************************************
 * Name:      ViewerApp.cpp
 * Purpose:   Code for Application Class
 * Author:    Oleh Hnoievets ()
 * Created:   2024-12-07
 * Copyright: Oleh Hnoievets ()
 * License:
 **************************************************************/

#include "wx_pch.h"
#include "ViewerApp.h"

//(*AppHeaders
#include "ViewerMain.h"
#include <wx/image.h>
//*)

IMPLEMENT_APP(ViewerApp);

bool ViewerApp::OnInit()
{
    //(*AppInitialize
    bool wxsOK = true;
    wxInitAllImageHandlers();
    if ( wxsOK )
    {
    	ViewerFrame* Frame = new ViewerFrame(0);
    	Frame->Show();
    	SetTopWindow(Frame);
    }
    //*)
    return wxsOK;

}
