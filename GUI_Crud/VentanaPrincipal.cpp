#include <wx/wx.h>
#include <wx/listctrl.h>
#include <wx/choicebk.h> // Para el sistema de páginas
#include <vector>
#include "DBManager.h"

class MyFrame : public wxFrame {
private:
    DBManager* bd;
    wxChoicebook* libroOpciones;
    
    // Componentes de la Tabla (Ver)
    wxListCtrl* listaUsuarios;
    
    // Componentes de Formulario (Agregar/Editar)
    wxTextCtrl *txtNombre, *txtRango, *txtEmail, *txtPais, *txtTelefono;
    int idSeleccionado = -1;

public:
    MyFrame() : wxFrame(NULL, wxID_ANY, "Sistema de Gestion Dinamico", wxDefaultPosition, wxSize(900, 650)) {
        bd = new DBManager();
        bd->conectar();

        // El Choicebook es como un menu que cambia el contenido de la ventana
        libroOpciones = new wxChoicebook(this, wxID_ANY);

        // --- PAGINA 1: MENU PRINCIPAL / VER USUARIOS ---
        wxPanel* pnlVer = new wxPanel(libroOpciones);
        wxBoxSizer* szVer = new wxBoxSizer(wxVERTICAL);
        
        wxStaticText* lblVer = new wxStaticText(pnlVer, wxID_ANY, "1.- LISTADO DE USUARIOS REGISTRADOS", wxDefaultPosition, wxDefaultSize, wxALIGN_CENTER);
        lblVer->SetFont(wxFont(12, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
        
        listaUsuarios = new wxListCtrl(pnlVer, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLC_REPORT | wxBORDER_SUNKEN);
        ConfigurarTabla();
        
        szVer->Add(lblVer, 0, wxALL | wxCENTER, 10);
        szVer->Add(listaUsuarios, 1, wxALL | wxEXPAND, 10);
        pnlVer->SetSizer(szVer);

        // --- PAGINA 2: AGREGAR / EDITAR ---
        wxPanel* pnlForm = new wxPanel(libroOpciones);
        wxBoxSizer* szForm = new wxBoxSizer(wxVERTICAL);
        
        wxStaticText* lblForm = new wxStaticText(pnlForm, wxID_ANY, "2.- FORMULARIO DE REGISTRO / EDICION");
        lblForm->SetFont(wxFont(12, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));

        wxFlexGridSizer* grid = new wxFlexGridSizer(5, 2, 10, 10);
        grid->AddGrowableCol(1);
        
        txtNombre = new wxTextCtrl(pnlForm, wxID_ANY);
        txtRango = new wxTextCtrl(pnlForm, wxID_ANY);
        txtEmail = new wxTextCtrl(pnlForm, wxID_ANY);
        txtPais = new wxTextCtrl(pnlForm, wxID_ANY);
        txtTelefono = new wxTextCtrl(pnlForm, wxID_ANY);

        grid->Add(new wxStaticText(pnlForm, wxID_ANY, "Nombre:")); grid->Add(txtNombre, 1, wxEXPAND);
        grid->Add(new wxStaticText(pnlForm, wxID_ANY, "Rango:")); grid->Add(txtRango, 1, wxEXPAND);
        grid->Add(new wxStaticText(pnlForm, wxID_ANY, "Email:")); grid->Add(txtEmail, 1, wxEXPAND);
        grid->Add(new wxStaticText(pnlForm, wxID_ANY, "Pais:")); grid->Add(txtPais, 1, wxEXPAND);
        grid->Add(new wxStaticText(pnlForm, wxID_ANY, "Telefono:")); grid->Add(txtTelefono, 1, wxEXPAND);

        wxButton* btnGuardar = new wxButton(pnlForm, wxID_ANY, "Ejecutar Operacion (Guardar/Cambiar)");
        
        szForm->Add(lblForm, 0, wxALL | wxCENTER, 10);
        szForm->Add(grid, 0, wxALL | wxEXPAND, 20);
        szForm->Add(btnGuardar, 0, wxALL | wxCENTER, 10);
        pnlForm->SetSizer(szForm);

        // --- PAGINA 3: BORRAR ---
        wxPanel* pnlBorrar = new wxPanel(libroOpciones);
        wxBoxSizer* szBorrar = new wxBoxSizer(wxVERTICAL);
        wxStaticText* lblBorrar = new wxStaticText(pnlBorrar, wxID_ANY, "4.- ELIMINACION DE REGISTROS\n(Selecciona un usuario en la pestaña 'Ver' primero)");
        wxButton* btnEliminar = new wxButton(pnlBorrar, wxID_ANY, "Eliminar Seleccionado", wxDefaultPosition, wxSize(200, 50));
        btnEliminar->SetBackgroundColour(*wxRED);
        btnEliminar->SetForegroundColour(*wxWHITE);

        szBorrar->Add(lblBorrar, 0, wxALL | wxCENTER, 20);
        szBorrar->Add(btnEliminar, 0, wxALL | wxCENTER, 10);
        pnlBorrar->SetSizer(szBorrar);

        // Agregar las pestañas al libro (Como el menu de consola)
        libroOpciones->AddPage(pnlVer, "1.- Ver Usuarios");
        libroOpciones->AddPage(pnlForm, "2.- Agregar / Editar");
        libroOpciones->AddPage(pnlBorrar, "4.- Borrar Usuario");

        // Eventos
        btnGuardar->Bind(wxEVT_BUTTON, &MyFrame::OnGuardar, this);
        btnEliminar->Bind(wxEVT_BUTTON, &MyFrame::OnEliminar, this);
        listaUsuarios->Bind(wxEVT_LIST_ITEM_SELECTED, &MyFrame::OnItemSelected, this);
        libroOpciones->Bind(wxEVT_CHOICEBOOK_PAGE_CHANGED, &MyFrame::OnPageChanged, this);

        ActualizarTabla();
    }

    void ConfigurarTabla() {
        listaUsuarios->InsertColumn(0, "ID", wxLIST_FORMAT_LEFT, 40);
        listaUsuarios->InsertColumn(1, "Nombre", wxLIST_FORMAT_LEFT, 150);
        listaUsuarios->InsertColumn(2, "Rango", wxLIST_FORMAT_LEFT, 60);
        listaUsuarios->InsertColumn(3, "Email", wxLIST_FORMAT_LEFT, 180);
        listaUsuarios->InsertColumn(4, "Pais", wxLIST_FORMAT_LEFT, 100);
        listaUsuarios->InsertColumn(5, "Telefono", wxLIST_FORMAT_LEFT, 120);
    }

    void OnPageChanged(wxChoicebookEvent& event) {
        if (event.GetSelection() == 0) ActualizarTabla(); // Si entra a "Ver", refresca
    }

    void OnItemSelected(wxListEvent& event) {
        long idx = event.GetIndex();
        idSeleccionado = wxAtoi(listaUsuarios->GetItemText(idx, 0));
        txtNombre->SetValue(listaUsuarios->GetItemText(idx, 1));
        txtRango->SetValue(listaUsuarios->GetItemText(idx, 2));
        txtEmail->SetValue(listaUsuarios->GetItemText(idx, 3));
        txtPais->SetValue(listaUsuarios->GetItemText(idx, 4));
        txtTelefono->SetValue(listaUsuarios->GetItemText(idx, 5));
        
        // Al seleccionar, mandarlo a la pestaña de edicion automaticamente si quiere
        wxLogStatus("Usuario ID %d seleccionado.", idSeleccionado);
    }

    void OnGuardar(wxCommandEvent& event) {
        Usuario u;
        u.id = idSeleccionado;
        u.nombre = txtNombre->GetValue().ToStdString();
        u.rango = wxAtoi(txtRango->GetValue());
        u.email = txtEmail->GetValue().ToStdString();
        u.pais = txtPais->GetValue().ToStdString();
        u.telefono = txtTelefono->GetValue().ToStdString();

        if (idSeleccionado == -1) {
            if(bd->insertar(u)) wxMessageBox("Agregado con exito");
        } else {
            if(bd->actualizar(u)) wxMessageBox("Actualizado con exito");
        }
        
        LimpiarCampos();
        libroOpciones->SetSelection(0); // Regresa a la lista
    }

    void OnEliminar(wxCommandEvent& event) {
        if (idSeleccionado != -1) {
            if (bd->eliminar(idSeleccionado)) {
                wxMessageBox("Registro eliminado");
                LimpiarCampos();
                libroOpciones->SetSelection(0);
            }
        } else {
            wxMessageBox("Primero selecciona un usuario en la pestaña 'Ver'");
        }
    }

    void ActualizarTabla() {
        listaUsuarios->DeleteAllItems();
        std::vector<Usuario> lista = bd->obtenerTodos();
        for (size_t i = 0; i < lista.size(); ++i) {
            long idx = listaUsuarios->InsertItem(i, wxString::Format("%d", lista[i].id));
            listaUsuarios->SetItem(idx, 1, wxString::FromUTF8(lista[i].nombre.c_str()));
            listaUsuarios->SetItem(idx, 2, wxString::Format("%d", lista[i].rango));
            listaUsuarios->SetItem(idx, 3, wxString::FromUTF8(lista[i].email.c_str()));
            listaUsuarios->SetItem(idx, 4, wxString::FromUTF8(lista[i].pais.c_str()));
            listaUsuarios->SetItem(idx, 5, wxString::FromUTF8(lista[i].telefono.c_str()));
        }
    }

    void LimpiarCampos() {
        txtNombre->Clear(); txtRango->Clear(); txtEmail->Clear();
        txtPais->Clear(); txtTelefono->Clear();
        idSeleccionado = -1;
    }

    virtual ~MyFrame() { delete bd; }
};

class MyApp : public wxApp {
public:
    virtual bool OnInit() { (new MyFrame())->Show(); return true; }
};
wxIMPLEMENT_APP(MyApp);
