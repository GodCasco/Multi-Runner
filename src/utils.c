#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "utils.h"

Message* createMessage(MessageType type, pid_t runnerPid, int idUser, char* command, char* fifoPrivado){
    Message* newMessage = malloc(sizeof(Message));

    newMessage->type = type;
    newMessage->runnerPid = runnerPid;
    newMessage->idUser = idUser;
    strcpy(newMessage->command, command);
    strcpy(newMessage->fifoPrivado, fifoPrivado);

    return newMessage;
}

void freeSystemMessages(char **systemMessages){
    free(systemMessages[0]);
    free(systemMessages[1]);
    free(systemMessages[2]);
    free(systemMessages);
}

void autorizaRR(RRQueue *rr, Message *emExecucao, int *numExecucao, int limite){
    Message message;
    if(*numExecucao >= limite) return;

    if(rrNext(rr, &message)){
        gettimeofday(&message.inicio, NULL);
        emExecucao[(*numExecucao)++] = message;

        int fdResposta = open(message.fifoPrivado, O_WRONLY);
        int resposta = 1;
        write(fdResposta, &resposta, sizeof(int));
        close(fdResposta);
    }
}

void autorizaFCFS(FCFSQueue *fcfs, Message *emExecucao, int *numExecucao, int limite){
    Message message;
    if(*numExecucao >= limite) return;

    if(fcfsNext(fcfs, &message)){
        gettimeofday(&message.inicio, NULL);
        emExecucao[(*numExecucao)++] = message;

        int fdResposta = open(message.fifoPrivado, O_WRONLY);
        int resposta = 1;
        write(fdResposta, &resposta, sizeof(int));
        close(fdResposta);
    }
}

void initQueue(Queue *q){
    q->size = 0;
}

void enqueue(Queue *q, Message *message){
    if(q->size < MAX)
        q->items[q->size++] = *message;
}

void initRRQueue(RRQueue *rr){
    rr->numUsers = 0;
}

int findUser(RRQueue *rr, int idUser){
    for(int i = 0; i < rr->numUsers; i++)
        if(rr->users[i].items[0].idUser == idUser)
            return i;
    return -1;
}

void rrEnqueue(RRQueue *rr, Message *message){
    int idex = findUser(rr, message->idUser);

    if(idex == -1){
        initQueue(&rr->users[rr->numUsers]);
        rr->users[rr->numUsers].idUser = message->idUser;
        enqueue(&rr->users[rr->numUsers], message);
        rr->numUsers++;
    }

    else{
        enqueue(&rr->users[idex], message);
    }
}

int rrNext(RRQueue *rr, Message *message){
    for(int i = 0; i < rr->numUsers; i++){
        if(rr->users[i].size > 0) {
            *message = rr->users[i].items[0];

            for(int k = 0; k < rr->users[i].size - 1; k++)
                rr->users[i].items[k] = rr->users[i].items[k+1];

            rr->users[i].size--;

            Queue tmp = rr->users[i];

            for(int j = i; j < rr->numUsers - 1; j++)
                rr->users[j] = rr->users[j+1];

            rr->users[rr->numUsers - 1] = tmp;

            return 1;
        }
    }

    return 0;
}

int rrCount(RRQueue *rr){
    int numEspera = 0;
    for(int i = 0; i < rr->numUsers; i++){
        for(int j = 0; j < rr->users[i].size; j++){
            numEspera++;
        }
    }
    return numEspera;
}

Stats *rrGiveStats(RRQueue *rr, int numExecucao, Message *emExecucao){
    Stats *stats = malloc(sizeof(Stats));

    int numEspera = 0;

    for(int i = 0; i < numExecucao; i++){
        stats->usersExec[i] = emExecucao[i].idUser;
        stats->commandExec[i] = emExecucao[i].runnerPid;
    }

    for(int i = 0; i < rr->numUsers; i++){
        for(int j = 0; j < rr->users[i].size; j++){
            stats->usersEspera[numEspera] = rr->users[i].items[j].idUser;
            stats->commandEspera[numEspera] = rr->users[i].items[j].runnerPid;
            numEspera++;
        }
    }

    stats->numExecucao = numExecucao;
    stats->numEspera = numEspera;

    return stats;
}

void initFCFSQueue(FCFSQueue *fcfs){
    fcfs->size = 0;
}

Stats *fcfsGiveStats(FCFSQueue *fcfs, int numExecucao, Message *emExecucao){
    Stats *stats = malloc(sizeof(Stats));

    int numEspera = 0;

    for(int i = 0; i < numExecucao; i++){
        stats->usersExec[i] = emExecucao[i].idUser;
        stats->commandExec[i] = emExecucao[i].runnerPid;
    }

    for(int i = 0; i < fcfs->size; i++){
        stats->usersEspera[numEspera] = fcfs->items[i].idUser;
        stats->commandEspera[numEspera] = fcfs->items[i].runnerPid;
        numEspera++;
    }

    stats->numExecucao = numExecucao;
    stats->numEspera = numEspera;

    return stats;
}

int fcfsNext(FCFSQueue *fcfs, Message *message){
    if(fcfs->size == 0) return 0;

    *message = fcfs->items[0];

    for(int i = 0; i < fcfs->size - 1; i++)
        fcfs->items[i] = fcfs->items[i+1];
    fcfs->size--;

    return 1;
}

void fcfsEnqueue(FCFSQueue *fcfs, Message *message){
    if(fcfs->size < MAX)
        fcfs->items[fcfs->size++] = *message;
}

long timeval_diff_ms(struct timeval *inicio, struct timeval *fim){
    return (fim->tv_sec - inicio->tv_sec) * 1000 + (fim->tv_usec - inicio->tv_usec) / 1000;
}

void mklog(Message *emExecucao, long duracao, int log, int i){
    char linha[256];
    int len = snprintf(linha, sizeof(linha), 
        "idUser: %d | commandId: %d | duracao: %ld ms\n",
        emExecucao[i].idUser,
        emExecucao[i].runnerPid,
        duracao);

    write(log, linha, len);
}