#include <iostream>
#include <sqlite3.h>

using namespace std;

// Esta función se ejecuta por cada fila que devuelva la consulta
int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        // argv[i] tiene el dato, azColName[i] tiene el nombre de la columna
        cout << azColName[i] << ": " << (argv[i] ? argv[i] : "NULL") << " | ";
    }
    cout << endl << "-------------------------------------------------" << endl;
    return 0;
}

int main() {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;

    // Abrimos la base de datos (esta vez normal para poder operar)
    rc = sqlite3_open("PrimerSQL.db", &db);

    if (rc != SQLITE_OK) {
        cout << "Error al abrir: " << sqlite3_errmsg(db) << endl;
        return 1;
    }

    cout << "--- LISTADO DE USUARIOS ---" << endl << endl;

    // La consulta SQL
    const char* sql = "SELECT name, country, email FROM myTable;";
	
	//Si Quisiera mostrar todoa la base de datos
	//const char* sql ="SELECT * FROM myTable;
	
	
	
    // Ejecutamos la consulta pasándole la función 'callback'
    rc = sqlite3_exec(db, sql, callback, 0, &zErrMsg);

    if (rc != SQLITE_OK) {
        cout << "Error en SQL: " << zErrMsg << endl;
        sqlite3_free(zErrMsg);
    }

    sqlite3_close(db);
    
    cout << "\nConsulta finalizada. Presiona Enter...";
    cin.get();
    return 0;
}
