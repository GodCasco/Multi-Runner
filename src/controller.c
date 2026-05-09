#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "structs.h"
#include "utils.h"

int main(int argc, char *argv[]){
    int limite;

    if(argc < 3) {
        write(2, "Estrutura: ./controller <parallel-commands> <sched-policy>\n", 60);
        exit(1);
    }


    limite = atoi(argv[1]);
    if(limite <= 0){
        write(2, "Erro: parallel-commands deve ser um inteiro positivo\n", 53);
        exit(1);
    }

    if(strcmp(argv[2], "RR") != 0 && strcmp(argv[2], "FCFS") != 0){
        write(2, "Erro: invalid sched policy (RR/FCFS)\n", 38);
        exit(1);
    }
    
    RRQueue *rr = malloc(sizeof(RRQueue));
    initRRQueue(rr);
    FCFSQueue *fcfs = malloc(sizeof(FCFSQueue));
    initFCFSQueue(fcfs);

    Message *emExecucao = malloc(limite * sizeof(Message));
    int numExecucao = 0;
    
    mkfifo("tmp/fifogeral", 0666);
    int fifo = open("tmp/fifogeral", O_RDONLY);
    int fifoEscrita = open("tmp/fifogeral", O_WRONLY | O_NONBLOCK);
    int log = open("tmp/log.txt", O_WRONLY | O_CREAT | O_APPEND, 0666);
    char fifoShutdown[64] = "";

    Message *message = malloc(sizeof(Message));
    int ativo = 1;
    int ending = 0;

    while(ativo){
        read(fifo, message, sizeof(Message));


/*      printf("\ntype: %d\nrunnerPid: %d\nidUser: %d\ncommand: %s\nfifoPrivado: %s\n",
        message->type,
        message->runnerPid,
        message->idUser,
        message->command,
        message->fifoPrivado);
*/
        
        if(message->type == END && ending == 0){
            ending = 1;
            strcpy(fifoShutdown, message->fifoPrivado);
            int numEspera;

            if(strcmp(argv[2], "RR") == 0)
                numEspera = rrCount(rr);
            else
                numEspera = fcfs->size;
            
            if(numExecucao == 0 && numEspera == 0){
                int fdResposta = open(message->fifoPrivado, O_WRONLY);
                int resposta = 1;
                write(fdResposta, &resposta, sizeof(int));
                close(fdResposta);
                ativo = 0;
            }
        }

        if(message->type == STATUS){
            Stats *stats;
            if(strcmp(argv[2], "RR") == 0)
                stats = rrGiveStats(rr,numExecucao, emExecucao);
            else
                stats = fcfsGiveStats(fcfs, numExecucao, emExecucao);
            

            int fdResposta = open(message->fifoPrivado, O_WRONLY);
            write(fdResposta, stats, sizeof(Stats));
            close(fdResposta);
            free(stats);
        }

        else if(message->type == NEW){
            if(strcmp(argv[2], "RR") == 0){
                rrEnqueue(rr, message);
                autorizaRR(rr, emExecucao, &numExecucao, limite);
            }
            else{
                fcfsEnqueue(fcfs, message);
                autorizaFCFS(fcfs, emExecucao, &numExecucao, limite);
            }
        }

        else if(message->type == DONE){
            for(int i = 0; i < numExecucao; i++){
                if(emExecucao[i].runnerPid == message->runnerPid){
                    struct timeval fim;
                    gettimeofday(&fim, NULL);
                    long duracao = timeval_diff_ms(&emExecucao[i].inicio, &fim);
                    mklog(emExecucao, duracao, log, i);

                    emExecucao[i] = emExecucao[--numExecucao];
                    break;
                }
            }
            if(strcmp(argv[2], "RR") == 0)
                autorizaRR(rr, emExecucao, &numExecucao, limite);
            else
                autorizaFCFS(fcfs, emExecucao, &numExecucao, limite);

            if(ending && numExecucao == 0){
                int fdResposta = open(fifoShutdown, O_WRONLY);
                int resposta = 1;
                write(fdResposta, &resposta, sizeof(int));
                close(fdResposta);
                ativo = 0;
            }
        }
    }

    free(rr);
    free(fcfs);
    close(fifo);
    close(fifoEscrita);
    close(log);
    unlink("tmp/fifogeral");

    return 0;
}