#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <mqueue.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>
#include "kv-store.h"

#define SERVER_QUEUE "/server_queue"
#define CLIENT_QUEUE_TEMPLATE "/client_queue_%d"
#define MAX_MSG_SIZE 1024

typedef struct {
    long type;
    pid_t pid;
    char data[MAX_MSG_SIZE];
} Message;

void *handle_client(void *arg);

int main() {
    mqd_t server_queue;
    struct mq_attr attr;
    attr.mq_flags = 0;
    attr.mq_maxmsg = 10;
    attr.mq_msgsize = sizeof(Message);
    attr.mq_curmsgs = 0;

    server_queue = mq_open(SERVER_QUEUE, O_CREAT | O_RDWR, 0666, &attr);

    if (server_queue == -1) {
        perror("Error opening server queue");
        exit(EXIT_FAILURE);
    }

    printf("Server waiting for messages...\n");

    while (1) {
        Message msg;
        if (mq_receive(server_queue, (char *)&msg, sizeof(Message), NULL) == -1) {
            perror("Error receiving message");
            continue;
        }

        pthread_t thread;
        Message *msg_copy = malloc(sizeof(Message));
        if (!msg_copy) {
            perror("Error allocating memory");
            continue;
        }
        memcpy(msg_copy, &msg, sizeof(Message));

        if (pthread_create(&thread, NULL, handle_client, msg_copy) != 0) {
            perror("Error creating thread");
            free(msg_copy);
        }
    }

    mq_close(server_queue);
    mq_unlink(SERVER_QUEUE);
    return 0;
}

void *handle_client(void *arg) {
    Message *msg = (Message *)arg;
    printf("Message received: %s\n", msg->data);

    char client_queue_name[64];
    snprintf(client_queue_name, sizeof(client_queue_name), CLIENT_QUEUE_TEMPLATE, msg->pid);
    
    printf("Attempting to open client queue: %s\n", client_queue_name);
    mqd_t client_queue = mq_open(client_queue_name, O_WRONLY);
    if (client_queue == -1) {
        perror("Error opening client queue");
        free(msg);
        return NULL;
    }

    Message response;
    memset(&response, 0, sizeof(Message));

    if (strncmp(msg->data, "get_value", 9) == 0) {
        int key;
        sscanf(msg->data + 10, "%d", &key);

        char value1[255];
        int N_value2;
        double V_value2[32];
        struct Coord value3;

        int result = get_value(key, value1, &N_value2, V_value2, &value3);
        if (result == -1) {
            snprintf(response.data, MAX_MSG_SIZE, "-1");
        } else {
            snprintf(response.data, MAX_MSG_SIZE, "%s|%d|", value1, N_value2);
            for (int i = 0; i < N_value2; i++) {
                char buffer[32];
                snprintf(buffer, sizeof(buffer), "%f ", V_value2[i]);
                strncat(response.data, buffer, MAX_MSG_SIZE - strlen(response.data) - 1);
            }
            char buffer[32];
            snprintf(buffer, sizeof(buffer), "|%d|%d", value3.x, value3.y);
            strncat(response.data, buffer, MAX_MSG_SIZE - strlen(response.data) - 1);
        }
    } else if (strncmp(msg->data, "exist", 5) == 0) {
        int key;
        sscanf(msg->data + 6, "%d", &key);
        int resultado = exist(key);
        snprintf(response.data, MAX_MSG_SIZE, "%d", resultado);
    } else if (strncmp(msg->data, "set_value", 9) == 0) {
        int key, N_value2;
        double V_value2[32];
        struct Coord value3;
        char value1[255];

        // Extract values with sscanf
        char vector_str[256];
        int x, y;

        int num_fields = sscanf(msg->data, "set_value|%d|%255[^|]|%d|%255[^|]|%d|%d", 
                                &key, value1, &N_value2, vector_str, &x, &y);

        if (num_fields != 6) {
            snprintf(response.data, MAX_MSG_SIZE, "Format error");
            goto send_response;
        }

        // Parse the values of vector V_value2
        char *token = strtok(vector_str, " ");
        int i = 0;
        while (token != NULL && i < 32) {
            V_value2[i++] = atof(token);
            token = strtok(NULL, " ");
        }

        value3.x = x;
        value3.y = y;

        // Call set_value
        int result = set_value(key, value1, N_value2, V_value2, value3);
        snprintf(response.data, MAX_MSG_SIZE, "%d", result);
    } else if (strncmp(msg->data, "delete_key", 10) == 0) {
        int key;
        sscanf(msg->data + 11, "%d", &key);
        int resultado = delete_key(key);
        snprintf(response.data, MAX_MSG_SIZE, "%d", resultado);
    } else if (strncmp(msg->data, "modify_value", 12) == 0) {
        int key, N_value2;
        double V_value2[32];
        struct Coord value3;
        char value1[255];

        char vector_str[256];
        int x, y;

        int num_fields = sscanf(msg->data, "modify_value|%d|%255[^|]|%d|%255[^|]|%d|%d", 
                                &key, value1, &N_value2, vector_str, &x, &y);

        if (num_fields != 6) {
            snprintf(response.data, MAX_MSG_SIZE, "Format error");
            goto send_response;
        }

        char *token = strtok(vector_str, " ");
        int i = 0;
        while (token != NULL && i < 32) {
            V_value2[i++] = atof(token);
            token = strtok(NULL, " ");
        }

        value3.x = x;
        value3.y = y;

        int result = modify_value(key, value1, N_value2, V_value2, value3);
        snprintf(response.data, MAX_MSG_SIZE, "%d", result);
    } else if (strncmp(msg->data, "destroy", 7) == 0) {
    	destroy();
    	snprintf(response.data, MAX_MSG_SIZE, "0");  // Confirmation that it executed correctly
    } else {
        snprintf(response.data, MAX_MSG_SIZE, "Unknown command error");
    }

send_response:
    mq_send(client_queue, (char *)&response, sizeof(Message), 0);
    mq_close(client_queue);
    free(msg);
    return NULL;
}

