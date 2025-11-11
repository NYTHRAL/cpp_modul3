#include <iostream>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>

int main() {
    auto response = cpr::Get(cpr::Url{"https://jsonplaceholder.typicode.com/users/1"});
    if (response.status_code == 200) {
        auto json_data = nlohmann::json::parse(response.text);
        std::string name = json_data["name"];
        std::string email = json_data["email"];

        std::cout << "Name: " << name << std::endl;
        std::cout << "Email: " << email << std::endl;
    } else {
        std::cerr << "ERROR!" << response.status_code << std::endl;
    }
    return 0;
}