#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080

int main() {
    int client_fd;
    struct sockaddr_in serv_addr;
    char *message = "Hello from the Client!";

    // 1. Create socket file descriptor (IPv4, TCP)
    if ((client_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT); // Convert port to network byte order

    // 2. Convert IPv4 address from text to binary form (127.0.0.1 is localhost)
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("Invalid address / Address not supported");
        close(client_fd);
        exit(EXIT_FAILURE);
    }

    // 3. Connect to the server
    if (connect(client_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Connection failed log");
        close(client_fd);
        exit(EXIT_FAILURE);
    }
    printf("Connected to server successfully!\n");

    // 4. Send a message to the server
    send(client_fd, message, strlen(message), 0);
    printf("Message sent to server.\n");

    // 5. Close the socket
    close(client_fd);
    return 0;
}
