#include <iostream>
#include <pqxx/pqxx>

using namespace std;

int main() {
	try {
		pqxx::connection conn("host=localhost port=5432 dbname=lesson3db user=Aenor password=1425");
		if (conn.is_open()) {
			cout << "Connected to " << conn.dbname() << endl;
		}
	} catch (const exception &e) {
		cerr << "Connection failed: " << e.what() << endl;
		return 1;
	}
return 0;
}