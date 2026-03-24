#include <iostream>
#include <sqlite3.h>
#include <string> 

using namespace std;

int callback(void *data, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        cout << azColName[i] << ": " << (argv[i] ? argv[i] : "NULL") << " | ";
    }
    cout << endl << "-------------------------------------------------" << endl;
    return 0;
}

int main() {
    sqlite3 *db;
    int ruta;
    char *zErrMsg = 0;
    int opciones;
    string sqlQuery;
    
     // Variables para capturar los datos del usuario
    string nombre, email, pais, telefono;
    int rango;
       
    int idBorrar;

    string nuevoPais, nuevoTelefono;


   	// Variables para la actualización
    int idActualizar;
    
    // 1. ABRIR LA BASE DE DATOS AL INICIO
    // Usamos sqlite3_open para tener permisos de lectura y escritura
    ruta = sqlite3_open("PrimerSQL.db", &db);

    if (ruta != SQLITE_OK) {
        cout << "ERROR: No se pudo conectar a la base de datos: " << sqlite3_errmsg(db) << endl;
        return 1;
    } else {
        cout << "==========================================" << endl;
        cout << "  STATUS: CONEXION ACTIVA" << endl;
        cout << "==========================================" << endl;
    }

    do {
        cout << "\nSelecciona la opcion que desees hacer:" << endl;
        cout << "1.- Ver usuarios." << endl;
        cout << "2.- Agregar usuario." << endl;
        cout << "3.- Editar usuario." << endl;
        cout << "4.- Borrar usuario." << endl;
        cout << "5.- Salir" << endl;
        cout << "Opcion: ";
        cin >> opciones;

        switch (opciones) {
        	case 1: {
                cout << "\n--- LISTADO DE USUARIOS ---" << endl;
                sqlQuery = "SELECT * FROM myTable;";
                // Ejecutamos la consulta
                int rc = sqlite3_exec(db, sqlQuery.c_str(), callback, 0, &zErrMsg);
                
                if (rc != SQLITE_OK) {
                    cout << "Error en la consulta: " << zErrMsg << endl;
                    sqlite3_free(zErrMsg);
                }
                break;
            }
			case 2: {
			    cout << "--- AGREGAR USUARIO ---" << endl;
			    cout << "Nombre: "; getline(cin >> ws, nombre);
			    cout << "Rango: "; cin >> rango;
			    cout << "Email: "; cin >> email;
			    cout << "Pais: "; cin >> pais;
			    cout << "Telefono: "; cin >> telefono;
			
			    // Reutilizamos la variable sqlQuery que declaraste arriba del switch
			    sqlQuery = "INSERT INTO myTable (name, numberrange, email, country, phone) VALUES ("
			               "'" + nombre + "', " + to_string(rango) + ", '" + email + "', '" + pais + "', '" + telefono + "');";
			
			    ruta = sqlite3_exec(db, sqlQuery.c_str(), NULL, 0, &zErrMsg);
			
			    if (ruta != SQLITE_OK) {
			        cout << "\nError al insertar: " << zErrMsg << endl;
			        sqlite3_free(zErrMsg);
			    } else {
			        cout << "\n¡Usuario '" << nombre << "' guardado con exito!" << endl;
			        
			        // OPCIONAL: En lugar de copiar todo el SELECT aquí, podrías 
			        // simplemente decirle al usuario que use la opción 1 para ver los cambios.
			        // O dejarlo como está si prefieres verlo de inmediato.
			    }
			    break;
			}
		    case 3: {
                cout << "--- EDITAR USUARIO ---" << endl;
            	cout << "Introduce el ID del usuario que deseas modificar: ";
			    cin >> idActualizar;
			
			    // 2. Pedir los nuevos datos
			    cout << "Introduce el nuevo Pais: ";
			    cin >> nuevoPais;
			    cout << "Introduce el nuevo Telefono: ";
			    cin >> nuevoTelefono;
			
			    // 3. Construir la sentencia SQL
			    // Nota: Usamos comillas simples ' ' para los valores de texto
				sqlQuery = "UPDATE myTable SET country = '" + nuevoPais + "', "
				           "phone = '" + nuevoTelefono + "' "
				           "WHERE id = " + to_string(idActualizar) + ";";
			    // 4. Ejecutar
			    ruta = sqlite3_exec(db, sqlQuery.c_str(), NULL, 0, &zErrMsg);
			
			    if (ruta != SQLITE_OK) {
			        cout << "Error al actualizar: " << zErrMsg << endl;
			        sqlite3_free(zErrMsg);
			    } else {
			        if (sqlite3_changes(db) > 0) {
			            cout << "¡Usuario con ID " << idActualizar << " actualizado con exito!" << endl;
			        } else {
			            cout << "No se encontro ningun usuario con el ID " << idActualizar << endl;
			        }
			    }
			    	break;
			}
                
		  case 4: {
		    cout << "--- BORRAR USUARIO ---" << endl;
		    cout << "Introduce el ID del registro que quieres eliminar: ";
		    cin >> idBorrar;
		
		    // Usamos la variable sqlQuery que ya declaramos al inicio del main
		    sqlQuery = "DELETE FROM myTable WHERE id = " + to_string(idBorrar) + ";";
		
		    // Ejecutamos usando sqlQuery
		    ruta = sqlite3_exec(db, sqlQuery.c_str(), NULL, 0, &zErrMsg);
		
		    if (ruta != SQLITE_OK) {
		        cout << "Error al borrar: " << zErrMsg << endl;
		        sqlite3_free(zErrMsg);
		    } else {
		        if (sqlite3_changes(db) > 0) {
		            cout << "¡Registro con ID " << idBorrar << " eliminado correctamente!" << endl;
		        } else {
		            cout << "No se encontro ningun registro con ese ID." << endl;
		        }
		    }
		    break;
		}              
            case 5:
                cout << "Saliendo del programa..." << endl;
                break;
            default:
                cout << "Opción invalida." << endl;
                break;
        }
    } while (opciones != 5);

    // 2. CERRAR SOLO CUANDO SALIMOS DEL BUCLE
    sqlite3_close(db);
    
    return 0;
}
