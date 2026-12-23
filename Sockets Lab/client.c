#include <arpa/inet.h>     // htons, inet_pton
#include <stdio.h>         // printf, fgets, perror
#include <stdlib.h>        // exit
#include <string.h>        // strlen, strcmp
#include <sys/socket.h>    // socket, connect, send, recv
#include <unistd.h>        // close
#define IP_ADDRESS "127.0.0.1"
#define PORT 8080
#define BUFFER_SIZE 1024

int main(void)
{
    // Creating client socket.
    int sock;
    struct sockaddr_in server_address;
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed.");
        return 1;
    }

    // Setting our server address.
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    if (inet_pton(AF_INET, IP_ADDRESS, &server_address.sin_addr) <= 0) {
        perror("Invalid address.");
        close(sock);
        return 1;
    }

    // Connecting to server.c
    if (connect(sock, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Connection failed.");
        close(sock);
        return 1;
    }
    printf("Connected to server successfully.\n");

    // While loop for inputs where we can continue to send messages to server.c
    while (1) {
        char buffer[BUFFER_SIZE + 1];
        int bytes_to_send;
        int total_sent = 0;
        int total_received = 0;

        printf("Enter message: ");

        if (fgets(buffer, BUFFER_SIZE + 1, stdin) == NULL) {
            break;
        }

        // Checks if user wants to exit program.
        if (strcmp(buffer, "exit\n") == 0 || strcmp(buffer, "exit") == 0) {
            break;
        }
        
        // Sending messages to server.c
        bytes_to_send = strlen(buffer);
        while (total_sent < bytes_to_send) {
            int bytes_sent = send(sock, buffer + total_sent, bytes_to_send - total_sent, 0);

            if (bytes_sent < 0) {
                perror("Sending bytes failed.");
                close(sock);
                return 1;
            }

            if (bytes_sent == 0) {
                break;
            }
            total_sent += bytes_sent;
        }

        if (total_sent < bytes_to_send) {
            break;
        }

        // Receiving echo back from server.c
        while (total_received < bytes_to_send) {
            int bytes_received = recv(sock, buffer + total_received, bytes_to_send - total_received, 0);

            if (bytes_received < 0) {
                perror("Receiving bytes failed.");
                close(sock);
                return 1;
            }

            if (bytes_received == 0) {
                printf("Server disconnected.\n");
                close(sock);
                return 1;
            }
            total_received += bytes_received;
        }
        
        // Display back the server.c response.
        buffer[total_received] = '\0';
        printf("Received: %s", buffer);
    }

    // Closing client socket.
    close(sock);
    return 0;
}

