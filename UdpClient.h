#pragma once
#include <iostream>
#include <WinSock2.h>
#include <WS2tcpip.h>
#include <cstdlib>
#include <string>
#pragma comment(lib, "Ws2_32.lib")


class UdpClient {
private:
    WSAData _wsa_data_;
    SOCKET _socket_;
    sockaddr_in _server_addr_{}, _client_addr_{};
    char* _buffer_ = new char[32];
    int _port_ = 12345;

    UdpClient() {
        int err = WSAStartup(MAKEWORD(2, 2), &_wsa_data_);
        _socket_ = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        _server_addr_.sin_family = AF_INET;
        std::string ip = "127.0.0.1";
        _server_addr_.sin_addr.s_addr = inet_addr(ip.c_str());
        _server_addr_.sin_port = htons(_port_); // Закончали создавать сокет
    };

    ~UdpClient() {
        closesocket(_socket_);
        WSACleanup();
    };

    void send_text() {
        int server_size = sizeof(_server_addr_);
        std::string hello = "Hello from Client";
        sendto(_socket_, hello.c_str(), hello.size(), 0, (const sockaddr*)&_server_addr_, server_size);

        int size_data = recvfrom(_socket_, _buffer_, 32, 0, (sockaddr*)&_server_addr_, &server_size);
        if (size_data > 0) {
            std::cout << _buffer_ << std::endl;
        }
    }
};