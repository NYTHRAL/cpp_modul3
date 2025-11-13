#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include <sqlite3.h>

using namespace std;
using json = nlohmann::json;



class TaskDataBase {
private:
	sqlite3* db;
public:
	TaskDataBase(const string& filename);
	void createTable();
	void addTask(const Tasks& task);
	void updateTask(int id, bool completed);
	vector<Tasks> getAllTasks();
	~TaskDataBase();
};

void TaskDataBase::createTable() {
	const char* sql = R"(
	CREATE TABLE tasks (
	id INTEGER PRYMARY KEY,
	title TEXT NOT NULL,
	comleted BOOLEAN DEFAULT 0
	);
)";

	char* errMsg = 0;
	int rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
	if(rc != SQLITE_OK) {
		cerr << "SQL ERROR: " << errMsg << endl;
	sqlite3_free(errMsg)
	}
}


class Tasks {
public:
	int id;
	string title;
	bool completed;

	Tasks(int i, string t, bool c) : id(i), title(t), completed(c) {}
};


class TaskManager {
private:
	TaskDataBase db;
public:
TaskManager(const string& dbFile);
void syncTasks();
void listTasks();
void completeTask(int id);
};

int main() {
	string command;
	TaskManager manager("task.db");
	cout << "Enter command(sync/list/complete/exit): ";
	cin >> command;

	
	while(true) {
		if (command == "exit") {
			break;
		} else if(command == "list") {
			manager.listTasks();
		} else if(command == "sync") {
			manager.syncTasks();
		} else if(command == "complete") {
			int id;
			cin >> id;
			manager.completeTask(id);
		}
	}
	return 0;
}