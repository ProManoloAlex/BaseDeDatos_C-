#include <iostream>
#include <sqlite3.h>

int main() {
    sqlite3 *db;
    int rc;

    // Intentamos abrir la base de datos en modo "Solo Lectura"
    // Si el archivo no existe, nos dará un error en lugar de crear uno vacío
    rc = sqlite3_open_v2("PrimerSQL.db", &db, SQLITE_OPEN_READONLY, NULL);

    if (rc == SQLITE_OK) {
        std::cout << "==========================================" << std::endl;
        std::cout << "  STATUS: BASE DE DATOS ENCONTRADA" << std::endl;
        std::cout << "==========================================" << std::endl;
        std::cout << "Se establecio la conexion con PrimerSQL.db" << std::endl;
        
        // Cerramos la conexión de prueba
        sqlite3_close(db);
    } else {
        std::cout << "==========================================" << std::endl;
        std::cout << "  STATUS: ERROR - ARCHIVO NO ENCONTRADO" << std::endl;
        std::cout << "==========================================" << std::endl;
        std::cout << "Detalles: " << sqlite3_errmsg(db) << std::endl;
        std::cout << "\nConsejo: Asegurate de que 'PrimerSQL.db' este en:" << std::endl;
        std::cout << "D:\\Codigos\\C++\\" << std::endl;
    }

    std::cout << "\nPresiona Enter para finalizar...";
    std::cin.get();
    return 0;
}
