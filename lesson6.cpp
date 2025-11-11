#include <iostream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;
using namespace std;

int main() {

json j = {
	{"name", "Alex"},
	{"age", 25},
	{"hobbies", {"reading", "coding"}}
};

cout << j.dump(4) << endl;

j["age"] = 26;
j["email"] = "aenortargaryen2025@gmail.com";

cout << j.dump(4) << endl;

	return 0;
}