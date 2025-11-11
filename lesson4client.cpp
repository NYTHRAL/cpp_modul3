#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
using namespace std;

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[1024] = {0};

    // Создаём сокет
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        cerr << "Socket creation error" << endl;
        return 1;
    }

    // Настраиваем адрес сервера
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);

    // Конвертируем IPv4 адрес
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        cerr << "Invalid address / Address not supported" << endl;
        return 1;
    }

    // Подключаемся к серверу
    if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        cerr << "Connection failed" << endl;
        return 1;
    }

    // Читаем сообщение от сервера
    int valread = read(sock, buffer, 1024);
    cout << "Server says: " << buffer << endl;

    close(sock);
    return 0;
}