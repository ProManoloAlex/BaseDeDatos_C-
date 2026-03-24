#include <iostream>
#include <sqlite3.h>
#include <string>

using namespace std;

int main() {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;

    // Variables para la actualización
    int idActualizar;
    string nuevoPais, nuevoTelefono;

    rc = sqlite3_open("PrimerSQL.db", &db);
    
    if (rc != SQLITE_OK) {
        cout << "Error al abrir BD" << endl;
        return 1;
    }

    // 1. Identificar a quién vamos a cambiar
    cout << "--- ACTUALIZAR USUARIO ---" << endl;
    cout << "Introduce el ID del usuario que deseas modificar: ";
    cin >> idActualizar;

    // 2. Pedir los nuevos datos
    cout << "Introduce el nuevo Pais: ";
    cin >> nuevoPais;
    cout << "Introduce el nuevo Telefono: ";
    cin >> nuevoTelefono;

    // 3. Construir la sentencia SQL
    // Nota: Usamos comillas simples ' ' para los valores de texto
    string sqlUpdate = "UPDATE myTable SET country = '" + nuevoPais + "', "
                       "phone = '" + nuevoTelefono + "' "
                       "WHERE id = " + to_string(idActualizar) + ";";

    // 4. Ejecutar
    rc = sqlite3_exec(db, sqlUpdate.c_str(), NULL, 0, &zErrMsg);

    if (rc != SQLITE_OK) {
        cout << "Error al actualizar: " << zErrMsg << endl;
        sqlite3_free(zErrMsg);
    } else {
        if (sqlite3_changes(db) > 0) {
            cout << "¡Usuario con ID " << idActualizar << " actualizado con exito!" << endl;
        } else {
            cout << "No se encontro ningun usuario con el ID " << idActualizar << endl;
        }
    }

    sqlite3_close(db);
    
    cout << "\nPresiona Enter para salir...";
    cin.ignore();
    cin.get();
    
    return 0;
}
