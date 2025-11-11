#include <iostream>
#include <sqlite3.h>

using namespace std;

int main() {


    sqlite3* db;
    int rc = sqlite3_open("tasks.db", &db);

    if (rc) {
        cout << "cannot open database: " << sqlite3_errmsg(db) << endl;
        return 0;
    }

    const char* sql = R"(
    CREATE TABLE IF NOT EXISTS tasks (
            id INTEGER PRYMARY KEY AUTOINCREMENT,
            title TEXT NOT NULL,
            description TEXT
        );
    )";

    char* errMsg = 0;
    rc = sqlite3_exec(db, sql, 0, 0, &errMsg);

    if (rc != SQLITE_OK) {
        cout << "SQL error: " << errMsg << endl;
        sqlite3_free(errMsg);
    } else {
        cout << "Table created successfully" << endl;
    }

    sqlite3_close(db);

    return 0;

}