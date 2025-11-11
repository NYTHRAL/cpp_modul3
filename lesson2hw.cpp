#include <sqlite3.h>
#include <iostream>
#include <string>
using namespace std;

static int callback(void* data, int argc, char** argv, char** azColName) {
    int id = atoi(argv[0]);
    string title = argv[1] ? argv[1] : "N/A";
    int completed = atoi(argv[2]);

    cout << "Task " << id << ": " << title 
         << " (" << (completed ? "completed" : "not completed") << ")" << endl;

    return 0;
}

int main() {
    sqlite3* db;
    int rc = sqlite3_open("tasks.db", &db);

    if (rc) {
        cout << "Cannot open database: " << sqlite3_errmsg(db) << endl;
        return 1;
    }

    // 1. Создаём таблицу
    const char* create_sql = R"(
        CREATE TABLE IF NOT EXISTS tasks (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            title TEXT NOT NULL,
            completed INTEGER DEFAULT 0
        );
    )";

    char* errMsg = 0;
    rc = sqlite3_exec(db, create_sql, 0, 0, &errMsg);

    if (rc != SQLITE_OK) {
        cout << "Create table error: " << errMsg << endl;
        sqlite3_free(errMsg);
        sqlite3_close(db);
        return 1;
    } else {
        cout << "Table created successfully." << endl;
    }

    // 2. Проверим, что таблица создана
    const char* test_sql = "SELECT COUNT(*) FROM tasks;";
    rc = sqlite3_exec(db, test_sql, 0, 0, &errMsg);
    if (rc != SQLITE_OK) {
        cout << "Test query error: " << errMsg << endl;
        sqlite3_free(errMsg);
        sqlite3_close(db);
        return 1;
    }

    // 3. Добавляем задачи
    const char* insert_sql1 = "INSERT INTO tasks (title, completed) VALUES ('Купить молоко', 0);";
    const char* insert_sql2 = "INSERT INTO tasks (title, completed) VALUES ('Сделать уроки', 0);";

    rc = sqlite3_exec(db, insert_sql1, 0, 0, &errMsg);
    if (rc != SQLITE_OK) {
        cout << "Insert error: " << errMsg << endl;
        sqlite3_free(errMsg);
        sqlite3_close(db);
        return 1;
    } else {
        cout << "Task 1 inserted." << endl;
    }

    rc = sqlite3_exec(db, insert_sql2, 0, 0, &errMsg);
    if (rc != SQLITE_OK) {
        cout << "Insert error: " << errMsg << endl;
        sqlite3_free(errMsg);
        sqlite3_close(db);
        return 1;
    } else {
        cout << "Task 2 inserted." << endl;
    }

    // 4. Выводим задачи
    const char* select_sql = "SELECT id, title, completed FROM tasks;";
    cout << "Reading tasks from database:" << endl;
    rc = sqlite3_exec(db, select_sql, callback, 0, &errMsg);

    if (rc != SQLITE_OK) {
        cout << "Select error: " << errMsg << endl;
        sqlite3_free(errMsg);
    }

    sqlite3_close(db);
    return 0;
}