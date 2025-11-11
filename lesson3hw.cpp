#include <iostream>
#include <pqxx/pqxx>
#include <string>
#include <exception>

using namespace std;

int main() {
	try {
		pqxx::connection conn("host=localhost port=5432 dbname=lesson3db user=Aenor password=1425");
		if (conn.is_open()) {
			cout << "Connected to " << conn.dbname() << endl;
		} else {
			cerr << "Connection failed: " << e.what() << endl;
		return 1;
		}

		pqxx::work txn(conn);

		const char* create_sql = R"(
		CREATE TABLE users (
		id INTEGER PRIMARY KEY GENERATED ALWAYS AS IDENTITY,
		name TEXT NOT NULL,
		email TEXT
		);
	)";

	txn.exec(create_sql);

	const char* insert1 = "INSERT INTO users (name, email) VALUES ('AENOR', 'aenor2025@HYDRA.COM');";
	const char* insert2 = "INSERT INTO users (name, email) VALUES ('DAENERYS', 'daenerys2026@HYDRA.COM');";

	txn.exec(insert1);
	txn.exec(insert2);

	const char* select_sql = "SELECT id, name, email FROM users;";
	pqxx::result result = txn.exec(select_sql);

	cout << "Users in database: " << endl;
	for (const auto& row : result) {
		int id = row[0].as<int>();
		string name = row[1].as<string>();
		string email = row[2].as<string>();

		cout << "User " << id << ": " << name << "( " << email << ")" << endl;
	}

	txn.commit();


	} catch (const exception&) {
		cerr << "Error" << endl;
		return 1;
	}

	return 0;

}