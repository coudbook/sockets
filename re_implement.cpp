#include <sys/socket.h>
#include <netinet/in.h>
#include <iostream>

int main() {
    in_addr server_sin_addr;
    server_sin_addr.s_addr = 0x01'00'00'7F;

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = 0x90'1F;
    server.sin_addr = server_sin_addr;

    std::cout<<"Creating socket"<<std::endl;
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        std::cout<<"Fucked 1"<<std::endl;
	return -1;
    }

    std::cout<<"Connecting"<<std::endl;
    int connect_return = connect(fd, (sockaddr *) &server, sizeof(server));
    if (connect_return < 0) {
        std::cout<<"Fucked 2"<<std::endl;
	return -1;
    }

    std::cout<<"Connected!"<<std::endl;
    return 0;
}
