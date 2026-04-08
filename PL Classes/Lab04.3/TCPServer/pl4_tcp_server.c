#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <pwd.h>

#define PORT 9999
#define MAX_BUFFER_SIZE 1024

// Function to get system uptime
long getUptime() {
    FILE *fp = fopen("/proc/uptime", "r");
    if (fp == NULL) {
        perror("Error opening /proc/uptime");
        exit(EXIT_FAILURE);
    }

    double uptime;
    fscanf(fp, "%lf", &uptime);
    fclose(fp);

    return (long)uptime;
}

int main() {
    int serverSocket, clientSocket;
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t addrLen = sizeof(clientAddr);
    char buffer[MAX_BUFFER_SIZE];

    // Create socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == -1) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set up server address struct
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);

    // Bind socket
    if (bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == -1) {
        perror("Error binding socket");
        close(serverSocket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(serverSocket, 5) == -1) {
        perror("Error listening for connections");
        close(serverSocket);
        exit(EXIT_FAILURE);
    }

    printf("\nTCP Server is listening...\n\n");

    // Accept connections and handle data
    while (1) {
        clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddr, &addrLen);
        if (clientSocket == -1) {
            perror("Error accepting connection");
            continue;
        }

        // Print the IP address number of the connected client
		printf("\nClient connected: %s and port %d\n", inet_ntoa(clientAddr.sin_addr), PORT);

        // Get the current user
        struct passwd *pw = getpwuid(getuid());
        const char *user = pw->pw_name;
        printf("User: %s\n", user);
		
		// Get and print system uptime
        long uptime = getUptime();
        printf("Uptime: %ld seconds\n", uptime);

        // Receive data from the client
        ssize_t bytesRead = recv(clientSocket, buffer, sizeof(buffer), 0);
        if (bytesRead <= 0) {
            perror("Error receiving data");
        } else {
            buffer[bytesRead] = '\0';  // Null-terminate the received data
            printf("The led has been turned %s", buffer);

            // Determine the LED status and print the corresponding message
            if (strcmp(buffer, "on") == 0) {
                printf("\n");
            } else if (strcmp(buffer, "off") == 0) {
                printf("\n");
            }
        }

        close(clientSocket);  // Close the client socket
    }

    close(serverSocket);  // Close the server socket

    return 0;
}
