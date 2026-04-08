#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>
#include <signal.h>
#include <netdb.h>

#define MAX_CLIENTS 10
#define BUF_SIZE 50
#define SERVER_PORT 9999
#define CSV_FILE_NAME "temperature_humidity_data.csv"
#define ACKNOWLEDGMENT "ACK"

struct sockaddr_in server_address, client_address;
socklen_t adl = sizeof(client_address);
int sock;
int qos;
int clientId;
int qosLevel;
int qosRead;

struct ClientInfo
{
    int id;
    struct sockaddr_in address;
    int qosLevel;
};

struct ClientInfo clients[MAX_CLIENTS];

void processQoS(char *data1, struct ClientInfo *client);
void processTemperatureAndHumidity(char *data, struct ClientInfo *client, char *filename);
void write_to_csv(const char *timestamp, const char *dataType, float value, int clientID, char *filename);
void handle_signal();
int findClientIndex(struct sockaddr_in address);
int addClient(struct sockaddr_in address);
void generate_unique_filename(char *filename);

int main(void)
{
    char line[BUF_SIZE], cliIPtext[INET_ADDRSTRLEN];
	

    // Create a UDP socket
    if ((sock = socket(AF_INET, SOCK_DGRAM, 0)) == -1)
    {
        perror("Failed to open socket");
        exit(1);
    }

    // Set up signal handling for graceful exit
    signal(SIGINT, handle_signal);

    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(SERVER_PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket
    if (bind(sock, (struct sockaddr *)&server_address, sizeof(server_address)) == -1)
    {
        perror("Bind failed");
        close(sock);
        exit(1);
    }

    char filename[50];
    generate_unique_filename(filename);
    FILE *csv_file = fopen(filename, "a");
    if (csv_file != NULL)
    {
        fprintf(csv_file, "ClientID, Time, Data, Value\n");
        fclose(csv_file);
        printf("\nCreated CSV file: %s\n", filename);
    }
    else
    {
        perror("Error opening CSV file");
        exit(EXIT_FAILURE);
    }

    puts("\nListening for UDP requests. Use CTRL+C to terminate the server");

    while (1)
    {
        int res = recvfrom(sock, line, BUF_SIZE, 0, (struct sockaddr *)&client_address, &adl);
		
        if (!inet_ntop(AF_INET, &client_address.sin_addr, cliIPtext, sizeof(cliIPtext)))
        {
            perror("Failed to convert client IP to text");
            close(sock);
            exit(1);
        }

        int clientIndex = findClientIndex(client_address);
        struct ClientInfo *currentClient;

        if (clientIndex == -1)
        {
            // New client, add to the list
            clientIndex = addClient(client_address);
            currentClient = &clients[clientIndex];

            printf("\nNew client connected - ID: %d, IP: %s, Port: %d\n", currentClient->id, cliIPtext, ntohs(currentClient->address.sin_port));
        }
        else
        {
            currentClient = &clients[clientIndex];
        }

        if (res == -1)
        {
            printf("Connection lost for client ID %d. Waiting for reconnect...\n", currentClient->id);
        }
        else
        {
            if (!currentClient->qosLevel && qosRead == 0)
            {
				processQoS(line, currentClient);
				qosRead = 1;
            }
			
			if (currentClient->qosLevel == 0){
				processTemperatureAndHumidity(line, currentClient, filename);
			}
            
			

            if (currentClient->qosLevel == 1)
            {
                processTemperatureAndHumidity(line, currentClient, filename);
				sendto(sock, ACKNOWLEDGMENT, strlen(ACKNOWLEDGMENT), 0, (struct sockaddr *)&currentClient->address, adl);
            }
        }
    }

    // Unreachable, but a good practice
    close(sock);
    exit(0);
}

void processQoS(char *data1, struct ClientInfo *client)
{
    if (sscanf(data1, "Starting QoS %d", &(client->qosLevel)) != 1)
    {
        fprintf(stderr, "Waiting QoS data: %s\n", data1);
        // Handle the error or ignore it based on your requirements
    }
    else
    {
		fflush(stdout);
        printf("\n\nReceived QoS message from client ID %d: %d\n", client->id, client->qosLevel);
		fflush(stdout);
    }
}

void processTemperatureAndHumidity(char *data, struct ClientInfo *client, char *filename)
{
    char dataType[50];
    float value;

    if (sscanf(data, "%19s = %f", dataType, &value) != 2)
    {
        return;
    }

    // Print temperature every 10 seconds
    if (strcmp(dataType, "Temperatura") == 0)
    {
        printf("Temperatura: %.2f\n", value);
    }
	
    // Print humidity every 15 seconds
    else if (strcmp(dataType, "Humidade") == 0)
    {
        printf("Humidade: %.2f\n", value);
    }

    time_t raw_time;
    struct tm *time_info;
    time(&raw_time);
    time_info = localtime(&raw_time);

    char timestamp[20];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", time_info);

    // Write data to CSV file
    write_to_csv(timestamp, dataType, value, client->id, filename);
}

void write_to_csv(const char *timestamp, const char *dataType, float value, int clientID, char *filename)
{
    FILE *csv_file = fopen(filename, "a");
    if (csv_file != NULL)
    {
        fprintf(csv_file, "%d,%s,%s,%.2f\n", clientID, timestamp, dataType, value);
        fclose(csv_file);
    }
    else
    {
        perror("Error opening CSV file");
        exit(EXIT_FAILURE);
    }
}

void handle_signal()
{
    printf("\nReceived CTRL + C. Closing the server.\n");

    // Additional cleanup operations if needed

    close(sock);
    exit(0);
}

int findClientIndex(struct sockaddr_in address)
{
    for (int i = 0; i < MAX_CLIENTS; i++)
    {
        if (memcmp(&clients[i].address, &address, sizeof(address)) == 0)
        {
            return i;
        }
    }
    return -1; // Client not found
}

int addClient(struct sockaddr_in address)
{
    for (int i = 0; i < MAX_CLIENTS; i++)
    {
        if (clients[i].id == 0)
        {
            clients[i].id = i + 1; // Assign a unique ID
            clients[i].address = address;
            clients[i].qosLevel = 0; // Initialize QoS level
            return i;
        }
    }
    return -1; // Max clients reached
}

void generate_unique_filename(char *filename)
{
    time_t raw_time;
    struct tm *time_info;
    char timestamp[20];

    // Get current time
    time(&raw_time);
    time_info = localtime(&raw_time);

    // Format timestamp
    strftime(timestamp, sizeof(timestamp), "%Y%m%d%H%M%S", time_info);

    // Create unique CSV filename
    snprintf(filename, 50, "logs/%s.csv", timestamp);
}
