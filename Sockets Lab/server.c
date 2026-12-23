#include <arpa/inet.h>     // sockaddr_in, INADDR_ANY, htons
#include <stdio.h>         // printf, perror
#include <stdlib.h>        // exit
#include <string.h>        // strlen
#include <sys/socket.h>    // socket, bind, listen, accept, recv, send
#include <unistd.h>        // close
#define PORT 8080
#define BUFFER_SIZE 1024

int main(void)
{
    // Creating server socket, error if fail.
    int server_fd, client_socket;
    struct sockaddr_in address;
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket creation failed.");
        return 1;
    }

    // Setting the server address.
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket, error if bind failed.
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding failed.");
        close(server_fd);
        return 1;
    }

    // Listening for incoming connections, error and close when fail.
    if (listen(server_fd, 3) < 0) {
        perror("Listening failed.");
        close(server_fd);
        return 1;
    }
    printf("Server is listening on port %d...\n", PORT);

    // While loop to keep server running.
    while (1) {
        struct sockaddr_in client_address;
        socklen_t address_length = sizeof(client_address);

        // Accepting client.c connection.
        client_socket = accept(server_fd, (struct sockaddr *)&client_address, &address_length);
        if (client_socket < 0) {
            perror("Accepting failed.");
            continue;
        }
        printf("Client connected successfully.\n");

        // Receiving and echo back our messages.
        while (1) {
            char buffer[BUFFER_SIZE + 1];
            int bytes_received;
            int total_sent = 0;

            // Receiving message from client.c
            bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
            if (bytes_received < 0) {
                perror("Receiving failed.");
                break;
            }

            if (bytes_received == 0) {
                printf("Client disconnected.\n");
                break;
            }
            buffer[bytes_received] = '\0';
            printf("Received: %s", buffer);

            // Sending messages back to client.c 
            while (total_sent < bytes_received) {
                int bytes_sent = send(client_socket, buffer + total_sent, bytes_received - total_sent, 0);

                if (bytes_sent < 0) {
                    perror("Sending data failed.");
                    break;
                }

                if (bytes_sent == 0) {
                    break;
                }
                total_sent += bytes_sent;
            }

            if (total_sent < bytes_received) {
                break;
            }
        }

        // Closing client.c connection.
        close(client_socket);
    } close(server_fd);
    return 0;
}
