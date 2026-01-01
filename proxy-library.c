#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <mqueue.h>
#include <errno.h>
#include <unistd.h>
#include "kv-store.h"

#define SERVER_QUEUE "/server_queue"
#define CLIENT_QUEUE_TEMPLATE "/client_queue_%d"
#define MAX_MSG_SIZE 1024

typedef struct {
    long type;
    pid_t pid;
    char data[MAX_MSG_SIZE];
} Message;

mqd_t open_client_queue() {
    char client_queue_name[64];
    snprintf(client_queue_name, sizeof(client_queue_name), CLIENT_QUEUE_TEMPLATE, getpid());
    
    struct mq_attr attr;
    attr.mq_flags = 0;
    attr.mq_maxmsg = 10;
    attr.mq_msgsize = sizeof(Message);
    attr.mq_curmsgs = 0;
    
    mqd_t client_queue = mq_open(client_queue_name, O_CREAT | O_RDWR, 0666, &attr);
    if (client_queue == -1) {
        perror("Error opening client queue");
        exit(EXIT_FAILURE);
    }
    return client_queue;
}

void send_request(const char *operation, const char *params, char *response) {
    printf("send_request: Sending operation %s with parameters %s\n", operation, params);

    mqd_t server_queue = mq_open(SERVER_QUEUE, O_WRONLY);
    if (server_queue == -1) {
        perror("Error opening server queue");
        exit(EXIT_FAILURE);
    }

    Message msg;
    memset(&msg, 0, sizeof(Message));
    msg.pid = getpid();
    snprintf(msg.data, MAX_MSG_SIZE, "%s|%s", operation, params);

    if (mq_send(server_queue, (char *)&msg, sizeof(Message), 0) == -1) {
        perror("Error sending message to server");
        exit(EXIT_FAILURE);
    }

    mq_close(server_queue);

    mqd_t client_queue = open_client_queue();
    if (client_queue == -1) {
        perror("Error opening client queue");
        exit(EXIT_FAILURE);
    }

    memset(&msg, 0, sizeof(Message));
    if (mq_receive(client_queue, (char *)&msg, sizeof(Message), NULL) == -1) {
        perror("Error receiving response from server");
        exit(EXIT_FAILURE);
    }

    printf("send_request: Response received: %s\n", msg.data);

    if (response) {
        strncpy(response, msg.data, MAX_MSG_SIZE);
        response[MAX_MSG_SIZE - 1] = '\0';
    } else {
        printf("send_request: Error! response is NULL\n");
    }

    mq_close(client_queue);
}


int destroy() {
    char response[MAX_MSG_SIZE];
    send_request("destroy", "", response);
    return atoi(response);
}

int set_value(int key, char *value1, int N_value2, double *V_value2, struct Coord value3) {
    char params[MAX_MSG_SIZE];
    snprintf(params, sizeof(params), "%d|%s|%d|", key, value1, N_value2);
    for (int i = 0; i < N_value2; i++) {
        char temp[32];
        snprintf(temp, sizeof(temp), "%lf", V_value2[i]);
        strncat(params, temp, sizeof(params) - strlen(params) - 1);
        strncat(params, " ", sizeof(params) - strlen(params) - 1);
    }
    char temp[32];
    snprintf(temp, sizeof(temp), "|%d|%d", value3.x, value3.y);
    strncat(params, temp, sizeof(params) - strlen(params) - 1);

    char response[MAX_MSG_SIZE];
    send_request("set_value", params, response);
    return atoi(response);
}

int get_value(int key, char *value1, int *N_value2, double *V_value2, struct Coord *value3) {
    char params[32], response[MAX_MSG_SIZE], response_copy[MAX_MSG_SIZE];
    snprintf(params, sizeof(params), "%d", key);
    
    send_request("get_value", params, response);
    printf("get_value: Server response: %s\n", response);

    // Check if the response is an error
    if (strncmp(response, "-1", 2) == 0) return -1;

    // Copy `response` to avoid modifying it with `strtok`
    strncpy(response_copy, response, MAX_MSG_SIZE);
    response_copy[MAX_MSG_SIZE - 1] = '\0';  // Ensure safe termination

    // Extract `value1` and `N_value2`
    char *token = strtok(response_copy, "|");
    if (!token) return -1;
    strncpy(value1, token, 255);
    value1[255] = '\0';  // Ensure safe termination

    // Extract `N_value2`
    token = strtok(NULL, "|");
    if (!token) return -1;
    *N_value2 = atoi(token);

    // Extract `V_value2`
    int i = 0;
    for (; i < *N_value2; i++) {
        token = strtok(NULL, "| ");
        if (!token) return -1;
        V_value2[i] = atof(token);
    }

    // Extract `value3->x` and `value3->y`
    token = strtok(NULL, "|");
    if (!token) return -1;
    value3->x = atoi(token);

    token = strtok(NULL, "|");
    if (!token) return -1;
    value3->y = atoi(token);

    return 0;
}


int modify_value(int key, char *value1, int N_value2, double *V_value2, struct Coord value3) {
    char params[MAX_MSG_SIZE];
    snprintf(params, sizeof(params), "%d|%s|%d|", key, value1, N_value2);
    for (int i = 0; i < N_value2; i++) {
        char temp[32];
        snprintf(temp, sizeof(temp), "%lf", V_value2[i]);
        strncat(params, temp, sizeof(params) - strlen(params) - 1);
        strncat(params, " ", sizeof(params) - strlen(params) - 1);
    }
    char temp[32];
    snprintf(temp, sizeof(temp), "|%d|%d", value3.x, value3.y);
    strncat(params, temp, sizeof(params) - strlen(params) - 1);

    char response[MAX_MSG_SIZE];
    send_request("modify_value", params, response);
    return atoi(response);
}

int delete_key(int key) {
    char params[32], response[MAX_MSG_SIZE];
    snprintf(params, sizeof(params), "%d", key);
    send_request("delete_key", params, response);
    return atoi(response);
}

int exist(int key) {
    char params[32], response[MAX_MSG_SIZE];
    snprintf(params, sizeof(params), "%d", key);
    send_request("exist", params, response);
    return atoi(response);
}

