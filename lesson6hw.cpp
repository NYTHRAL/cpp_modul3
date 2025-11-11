#include <iostream>
#include <nlohmann/json.hpp>
#include <vector>
#include <algorithm>

using json = nlohmann::json;
using namespace std;

int main() {
	//array users for json
	json users = json::array();

	users.push_back({
		{"name", "Alex"},
		{"email", "alex@gmail.com"},
		{"age", 25}
	});

	users.push_back({
		{"name", "Sahsa"},
		{"email", "Sahsa@gmail.com"},
		{"age", 19}
	});

	users.push_back({
		{"name", "Andro"},
		{"email", "andro@gmail.com"},
		{"age", 25}
	});

	//фильтрация ползовотелей
 
 	json filtered_users = json::array();

	for(const auto& user : users) {
		if(user["age"].get<int>() > 20) {
			filtered_users.push_back(user);
		}
	}

	//вывод отфильтрованных пользователей

	for(const auto& user : filtered_users) {
		cout << "Name: " << user["name"] << ", Email: " << user["email"] << endl;

		return 0;
	}
}