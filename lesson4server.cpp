#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
using namespace std;

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Создаём сокет
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == 0) {
        cerr << "Socket failed" << endl;
        return 1;
    }

    // Устанавливаем опции
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    // Настраиваем адрес
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);

    // Привязываем сокет к порту
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        cerr << "Bind failed" << endl;
        return 1;
    }

    // Начинаем слушать
    if (listen(server_fd, 3) < 0) {
        cerr << "Listen failed" << endl;
        return 1;
    }

    cout << "Server is listening on port 8080..." << endl;

    // Принимаем соединение
    new_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen);
    if (new_socket < 0) {
        cerr << "Accept failed" << endl;
        return 1;
    }

    // Отправляем сообщение клиенту
    string message = "Hello, welcome to RAPTOR ACADEMY";
    send(new_socket, message.c_str(), message.length(), 0);
    cout << "Message sent to client." << endl;

    close(new_socket);
    close(server_fd);

    return 0;
}