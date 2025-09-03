#ifndef WXGRIDVIEW_H
#define WXGRIDVIEW_H

#include <wx/grid.h>
#include "wxPoints.h"

class wxGridView : public wxGrid
{
    public:
        wxGridView(wxWindow* parent, const wxPoints* points);
        virtual ~wxGridView();

    protected:

    private:
        const wxPoints* m_dataCoords;
};

#endif // WXGRIDVIEW_H
