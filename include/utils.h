#ifndef UTILS_H_
#define UTILS_H_

#include "structs.h"
#include <fcntl.h>

Message* createMessage(MessageType type, pid_t runnerPid, int idUser, char* command, char* fifoPrivado);
void freeSystemMessages(char **systemMessages);
void autorizaRR(RRQueue *rr, Message *emExecucao, int *numExecucao, int limite);
void autorizaFCFS(FCFSQueue *fcfs, Message *emExecucao, int *numExecucao, int limite);

void initQueue(Queue *q);
void enqueue(Queue *q, Message *message);

void initRRQueue(RRQueue *rr);
int findUser(RRQueue *rr, int idUser);
void rrEnqueue(RRQueue *rr, Message *message);
int rrNext(RRQueue *rr, Message *message);
int rrCount(RRQueue *rr);
Stats *rrGiveStats(RRQueue *rr, int numExecucao, Message *emExecucao);

void initFCFSQueue(FCFSQueue *fcfs);
Stats *fcfsGiveStats(FCFSQueue *fcfs, int numExecucao, Message *emExecucao);
int fcfsNext(FCFSQueue *fcfs, Message *message);
void fcfsEnqueue(FCFSQueue *fcfs, Message *message);

long timeval_diff_ms(struct timeval *inicio, struct timeval *fim);
void mklog(Message *emExecucao, long duracao, int log, int i);

#endif