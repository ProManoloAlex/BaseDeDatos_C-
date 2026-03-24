#include "DBManager.h"

DBManager::DBManager() : db(nullptr) {}
DBManager::~DBManager() { if (db) sqlite3_close(db); }

bool DBManager::conectar() {
    return sqlite3_open("./PrimerSQL.db", &db) == SQLITE_OK;
}

std::vector<Usuario> DBManager::obtenerTodos() {
    std::vector<Usuario> lista;
    const char* sql = "SELECT id, name, numberrange, email, country, phone FROM myTable;";
    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            Usuario u;
            u.id = sqlite3_column_int(stmt, 0);
            u.nombre = (const char*)sqlite3_column_text(stmt, 1);
            u.rango = sqlite3_column_int(stmt, 2);
            u.email = (const char*)sqlite3_column_text(stmt, 3);
            u.pais = (const char*)sqlite3_column_text(stmt, 4);
            u.telefono = (const char*)sqlite3_column_text(stmt, 5);
            lista.push_back(u);
        }
    }
    sqlite3_finalize(stmt);
    return lista;
}

bool DBManager::insertar(const Usuario& u) {
    const char* sql = "INSERT INTO myTable (name, numberrange, email, country, phone) VALUES (?, ?, ?, ?, ?);";
    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return false;
    sqlite3_bind_text(stmt, 1, u.nombre.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, u.rango);
    sqlite3_bind_text(stmt, 3, u.email.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, u.pais.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, u.telefono.c_str(), -1, SQLITE_TRANSIENT);
    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    return (rc == SQLITE_DONE);
}

bool DBManager::actualizar(const Usuario& u) {
    const char* sql = "UPDATE myTable SET name=?, numberrange=?, email=?, country=?, phone=? WHERE id=?;";
    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return false;
    sqlite3_bind_text(stmt, 1, u.nombre.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, u.rango);
    sqlite3_bind_text(stmt, 3, u.email.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, u.pais.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, u.telefono.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 6, u.id);
    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    return (rc == SQLITE_DONE);
}

bool DBManager::eliminar(int id) {
    const char* sql = "DELETE FROM myTable WHERE id = ?;";
    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return false;
    sqlite3_bind_int(stmt, 1, id);
    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    return (rc == SQLITE_DONE);
}
