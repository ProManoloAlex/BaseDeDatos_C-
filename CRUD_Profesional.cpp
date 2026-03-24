#include <iostream>
#include <sqlite3.h>
#include <string>

using namespace std;

// Función callback para mostrar los datos del SELECT
int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        cout << azColName[i] << ": " << (argv[i] ? argv[i] : "NULL") << " | ";
    }
    cout << endl << "-------------------------------------------------" << endl;
    return 0;
}

int main() {
    sqlite3 *db;
    int rc;
    char *zErrMsg = 0;
    int opciones;

    // Variables para capturar datos
    string nombre, email, pais, telefono;
    int rango, idUsuario;

    // 1. Abrir la base de datos
    rc = sqlite3_open("PrimerSQL.db", &db);
    if (rc != SQLITE_OK) {
        cout << "Error al abrir BD: " << sqlite3_errmsg(db) << endl;
        return 1;
    }

    do {
        cout << "\n========== MENU CRUD (PREPARED STATEMENTS) ==========" << endl;
        cout << "1.- Ver usuarios" << endl;
        cout << "2.- Agregar usuario" << endl;
        cout << "3.- Editar usuario (Pais y Telefono)" << endl;
        cout << "4.- Borrar usuario" << endl;
        cout << "5.- Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opciones;

        switch (opciones) {
            case 1: { // SELECT
                cout << "\n--- LISTADO DE USUARIOS ---" << endl;
                const char* sql = "SELECT * FROM myTable;";
                sqlite3_exec(db, sql, callback, 0, &zErrMsg);
                break;
            }

            case 2: { // INSERT con Prepared Statement
                cout << "\n--- NUEVO REGISTRO ---" << endl;
                cout << "Nombre: "; getline(cin >> ws, nombre);
                cout << "Rango (num): "; cin >> rango;
                cout << "Email: "; cin >> email;
                cout << "Pais: "; cin >> pais;
                cout << "Telefono: "; cin >> telefono;

                const char* sql = "INSERT INTO myTable (name, numberrange, email, country, phone) VALUES (?, ?, ?, ?, ?);";
                sqlite3_stmt* stmt;

                sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
                
                // Enlazamos los valores a los "?"
                sqlite3_bind_text(stmt, 1, nombre.c_str(), -1, SQLITE_TRANSIENT);
                sqlite3_bind_int(stmt, 2, rango);
                sqlite3_bind_text(stmt, 3, email.c_str(), -1, SQLITE_TRANSIENT);
                sqlite3_bind_text(stmt, 4, pais.c_str(), -1, SQLITE_TRANSIENT);
                sqlite3_bind_text(stmt, 5, telefono.c_str(), -1, SQLITE_TRANSIENT);

                if (sqlite3_step(stmt) == SQLITE_DONE) {
                    cout << "¡Usuario guardado correctamente!" << endl;
                } else {
                    cout << "Error: " << sqlite3_errmsg(db) << endl;
                }
                sqlite3_finalize(stmt);
                break;
            }

            case 3: { // UPDATE con Prepared Statement
                cout << "\n--- EDITAR REGISTRO ---" << endl;
                cout << "ID del usuario a editar: "; cin >> idUsuario;
                cout << "Nuevo Pais: "; cin >> pais;
                cout << "Nuevo Telefono: "; cin >> telefono;

                const char* sql = "UPDATE myTable SET country = ?, phone = ? WHERE id = ?;";
                sqlite3_stmt* stmt;

                sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
                
                sqlite3_bind_text(stmt, 1, pais.c_str(), -1, SQLITE_TRANSIENT);
                sqlite3_bind_text(stmt, 2, telefono.c_str(), -1, SQLITE_TRANSIENT);
                sqlite3_bind_int(stmt, 3, idUsuario);

                if (sqlite3_step(stmt) == SQLITE_DONE && sqlite3_changes(db) > 0) {
                    cout << "¡Usuario actualizado!" << endl;
                } else {
                    cout << "No se encontro el ID o hubo un error." << endl;
                }
                sqlite3_finalize(stmt);
                break;
            }

            case 4: { // DELETE con Prepared Statement
                cout << "\n--- BORRAR REGISTRO ---" << endl;
                cout << "ID del usuario a eliminar: "; cin >> idUsuario;

                const char* sql = "DELETE FROM myTable WHERE id = ?;";
                sqlite3_stmt* stmt;

                sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
                sqlite3_bind_int(stmt, 1, idUsuario);

                if (sqlite3_step(stmt) == SQLITE_DONE && sqlite3_changes(db) > 0) {
                    cout << "¡Registro eliminado!" << endl;
                } else {
                    cout << "No se pudo eliminar (ID no existe)." << endl;
                }
                sqlite3_finalize(stmt);
                break;
            }

            case 5:
                cout << "Cerrando programa..." << endl;
                break;

            default:
                cout << "Opcion no valida." << endl;
                break;
        }
    } while (opciones != 5);

    sqlite3_close(db);
    return 0;
	}

