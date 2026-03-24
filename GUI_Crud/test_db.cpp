#include <iostream>
#include "DBManager.h"

int main() {
    DBManager bd;
    if (bd.conectar()) {
        std::cout << "Conexion exitosa a la BD!" << std::endl;
        if (bd.insertarPrueba("Usuario Test")) {
            std::cout << "Insercion de prueba correcta." << std::endl;
        }
    } else {
        std::cout << "Fallo la conexion." << std::endl;
    }
    return 0;
}
