//Advertencia En aplicaciones profesionales se usan "Prepared Statements" (con el símbolo ?) para evitar que si alguien escribe una comilla en su nombre, el programa se rompa o te hackeen la base de datos (Inyección SQL).

#include <iostream>
#include <sqlite3.h>
#include <string>

using namespace std;

// Función para mostrar los datos (nuestro SELECT)
int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        cout << azColName[i] << ": " << (argv[i] ? argv[i] : "NULL") << " | ";
    }
    cout << endl << "-------------------------------------------------" << endl;
    return 0;
}

int main() {
    sqlite3 *db;
    char *zErrMsg = 0;
    int rc;

    // Variables para capturar los datos del usuario
    string nombre, email, pais, telefono;
    int rango;

    rc = sqlite3_open("PrimerSQL.db", &db);
    if (rc != SQLITE_OK) {
        cout << "Error al abrir la BD: " << sqlite3_errmsg(db) << endl;
        return 1;
    }

    // --- CAPTURA DE DATOS ---
    cout << "--- REGISTRO DE NUEVO USUARIO ---" << endl;
    
    cout << "Introduce el nombre completo: ";
    getline(cin >> ws, nombre); // ws limpia el buffer para que getline no se salte
    
    cout << "Introduce un numero de rango: ";
    cin >> rango;
    
    cout << "Introduce el email: ";
    cin >> email;
    
    cout << "Introduce el pais: ";
    cin >> pais;
    
    cout << "Introduce el telefono: ";
    cin >> telefono;

    // --- CONSTRUCCIÓN DE LA CONSULTA ---
    // Concatenamos las variables dentro de la cadena SQL
    // ¡Ojo con las comillas simples ' ' para los textos!
    string sqlInsert = "INSERT INTO myTable (name, numberrange, email, country, phone) VALUES ("
                       "'" + nombre + "', " + to_string(rango) + ", '" + email + "', '" + pais + "', '" + telefono + "');";

    // Ejecutamos la inserción
    rc = sqlite3_exec(db, sqlInsert.c_str(), NULL, 0, &zErrMsg);

    if (rc != SQLITE_OK) {
        cout << "\nError al insertar datos: " << zErrMsg << endl;
        sqlite3_free(zErrMsg);
    } else {
        cout << "\n¡Usuario '" << nombre << "' guardado con exito!" << endl << endl;
    }

    // --- MOSTRAR RESULTADOS ---
    cout << "--- LISTADO ACTUALIZADO ---" << endl;
    const char* sqlSelect = "SELECT * FROM myTable;";
    sqlite3_exec(db, sqlSelect, callback, 0, &zErrMsg);

    sqlite3_close(db);

    cout << "\nPresiona Enter para salir...";
    cin.ignore(); // Limpia el buffer
    cin.get();    // Pausa el programa

    return 0;
}
