#include <wx/wx.h>

class MiApp : public wxApp {
public:
    virtual bool OnInit() {
        wxFrame *frame = new wxFrame(NULL, wxID_ANY, "Prueba Exitosa", wxDefaultPosition, wxSize(300, 200));
        wxStaticText *texto = new wxStaticText(frame, wxID_ANY, "¡wxWidgets configurado!", wxPoint(50, 50));
        frame->Show(true);
        return true;
    }
};

wxIMPLEMENT_APP(MiApp);
