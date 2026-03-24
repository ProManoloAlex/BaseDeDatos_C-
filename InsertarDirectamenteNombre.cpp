#include <iostream>
#include <sqlite3.h>
#include <string>

using namespace std;

// Esta función se ejecuta por cada fila que devuelva la consulta SELECT
int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        // Imprimimos nombre de columna y el valor (manejando NULLs)
        cout << azColName[i] << ": " << (argv[i] ? argv[i] : "NULL") << " | ";
    }
    cout << endl << "-------------------------------------------------" << endl;
    return 0;
}

int main() {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;

    // 1. Abrir la base de datos
    rc = sqlite3_open("PrimerSQL.db", &db);

    if (rc != SQLITE_OK) {
        cout << "Error al abrir la BD: " << sqlite3_errmsg(db) << endl;
        return 1;
    }

    // 2. OPERACIÓN DE INSERCIÓN (FORMA DIRECTA)
    // Usamos un nombre de variable único: sqlInsert
    string sqlInsert = "INSERT INTO myTable (name, numberrange, email, country, phone) "
                       "VALUES ('Juan Perez', 10, 'juan@email.com', 'Mexico', '555-1234');";

    cout << "Insertando nuevo registro..." << endl;
    
    // Ejecutamos el INSERT (Pasamos NULL en el callback porque no esperamos datos de vuelta)
    rc = sqlite3_exec(db, sqlInsert.c_str(), NULL, 0, &zErrMsg);

    if (rc != SQLITE_OK) {
        cout << "Error al insertar: " << zErrMsg << endl;
        sqlite3_free(zErrMsg);
    } else {
        cout << "¡Registro insertado con exito!" << endl << endl;
    }

    // 3. OPERACIÓN DE CONSULTA (SELECT)
    // Usamos un nombre de variable único: sqlSelect
    const char* sqlSelect = "SELECT * FROM myTable;";

    cout << "--- LISTADO ACTUALIZADO DE USUARIOS ---" << endl;

    // Ejecutamos el SELECT usando la función callback
    rc = sqlite3_exec(db, sqlSelect, callback, 0, &zErrMsg);

    if (rc != SQLITE_OK) {
        cout << "Error en la consulta SELECT: " << zErrMsg << endl;
        sqlite3_free(zErrMsg);
    }

    // 4. Cerrar la conexión
    sqlite3_close(db);

    cout << "\nProceso finalizado. Presiona Enter para salir...";
    cin.get(); 

    return 0;
}
