#ifndef STRUCTS_H_
#define STRUCTS_H_

#include <fcntl.h>
#include <sys/time.h>

#define MAX 1024

typedef enum {NEW, DONE, STATUS, END} MessageType;

typedef struct message{

    MessageType type;
    pid_t runnerPid;
    int idUser;
    char command[MAX];
    char fifoPrivado[64];
    struct timeval inicio;

} Message;

typedef struct command{

    char **args;
    int numArgs;
    char opp[4];
    char file[256];

} Command;

typedef struct queue{

    Message items[MAX];
    int size;
    int idUser;

} Queue;

typedef struct rrQueue{

    Queue users[MAX];
    int numUsers;
    
} RRQueue;

typedef struct fcfsQueue{

    Message items[MAX];
    int size;

} FCFSQueue;

typedef struct stats{
    int usersExec[32];
    int commandExec[32];
    int numExecucao;
    int usersEspera[32];
    int commandEspera[32];
    int numEspera;
} Stats;

#endif