#include <iostream>
#include <WinSock2.h>
#include <WS2tcpip.h>
#include <cstdlib>
#include <string>
#include "UdpClient.h"
#pragma comment(lib, "Ws2_32.lib")

class UdpServer {
private:
    WSAData _wsa_data;
    SOCKET _socket_;
    sockaddr_in _server_addr_{}, _client_addr_{};
    char* _buffer_ = new char[32];
    int _port_ = 12345;
public:
    UdpServer() {
        int err = WSAStartup(MAKEWORD(2, 2), &_wsa_data);
        _socket_ = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        _server_addr_.sin_family = AF_INET;
        _server_addr_.sin_addr.s_addr = INADDR_ANY;
        _server_addr_.sin_port = htons(_port_); // Закончали создавать сокет

        int err_s = bind(_socket_, (sockaddr*)&_server_addr_, sizeof(_server_addr_)); // Связь сокета с локальным адресом
        if (err_s == SOCKET_ERROR) {
            std::cout << "SOCKET ERROR" << std::endl;
            closesocket(_socket_);
            WSACleanup();
        }

    };
    ~UdpServer() {
        closesocket(_socket_);
        WSACleanup();
    };
    void recieve_and_answer() {
        int client_size = sizeof(_client_addr_);
        while (true) {
            std::cout << "Load.." << std::endl;
            int size_data = recvfrom(_socket_, _buffer_, 32, 0, (sockaddr*)&_client_addr_, &client_size);
            if (size_data > 0) {
                std::cout << _buffer_ << std::endl;
                std::string answer = "Hello from server";
                sendto(_socket_, answer.c_str(), answer.size(), 0, (const sockaddr*)&_client_addr_, client_size);
            }
        }
    }
};

int main()
{
    UdpServer server;
    server.recieve_and_answer();
}