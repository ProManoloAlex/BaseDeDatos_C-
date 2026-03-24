#ifndef DBMANAGER_H
#define DBMANAGER_H

#include <sqlite3.h>
#include <string>
#include <vector>

struct Usuario {
    int id;
    std::string nombre;
    int rango;
    std::string email;
    std::string pais;
    std::string telefono;
};

class DBManager {
private:
    sqlite3* db;
public:
    DBManager();
    ~DBManager();
    bool conectar();
    std::vector<Usuario> obtenerTodos();
    bool insertar(const Usuario& u);
    bool actualizar(const Usuario& u); // Nueva opción
    bool eliminar(int id);             // Nueva opción
};

#endif
