#include <iostream>
#include <sqlite3.h>
#include <string>

using namespace std;

int main() {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;
    int idBorrar;

    rc = sqlite3_open("PrimerSQL.db", &db);
    
    if (rc != SQLITE_OK) {
        cout << "Error al abrir BD" << endl;
        return 1;
    }

    // 1. Pedimos el ID al usuario
    cout << "Introduce el ID del registro que quieres eliminar (ej. el de Juan Perez): ";
    cin >> idBorrar;

    // 2. Construimos la sentencia SQL
    // DELETE FROM nombre_tabla WHERE columna = valor;
    string sqlDelete = "DELETE FROM myTable WHERE id = " + to_string(idBorrar) + ";";

    // 3. Ejecutamos
    rc = sqlite3_exec(db, sqlDelete.c_str(), NULL, 0, &zErrMsg);

    if (rc != SQLITE_OK) {
        cout << "Error al borrar: " << zErrMsg << endl;
        sqlite3_free(zErrMsg);
    } else {
        // sqlite3_changes(db) nos dice cuantas filas se vieron afectadas
        if (sqlite3_changes(db) > 0) {
            cout << "¡Registro con ID " << idBorrar << " eliminado correctamente!" << endl;
        } else {
            cout << "No se encontro ningun registro con ese ID." << endl;
        }
    }

    sqlite3_close(db);
    return 0;
}
