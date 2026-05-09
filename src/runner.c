#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <signal.h>
#include "utils.h"
#include "structs.h"
#include "validacoes.h"
#include "parser.h"
#include "execute.h"

int main(int argc, char* argv[]){

    signal(SIGINT, SIG_IGN);
    Message* message;
    int numCommands;
    char** systemMessages = malloc(3 * sizeof(char*));
    systemMessages[0] = malloc(64);
    systemMessages[1] = malloc(64);
    systemMessages[2] = malloc(64);

    validaArgumentos(argc, argv);

    char fifoPrivado[64];
    sprintf(fifoPrivado, "tmp/fifo_%d", getpid());
    mkfifo(fifoPrivado, 0666);

    int fifo = open("tmp/fifogeral", O_WRONLY | O_NONBLOCK);
    if (fifo == -1) {
        write(2, "Erro: controller não está a correr\n", 38);
        exit(1);
    }

    if(strcmp(argv[1], "-e") == 0){
        int idUser = atoi(argv[2]);
        if(idUser == 0){
            write(2, "Erro: intruduza um user-id válido\n", 36);
            exit(1);
        }

        message = createMessage(NEW, getpid(), idUser, argv[3], fifoPrivado);
        write(fifo, message, sizeof(Message));

        sprintf(systemMessages[0], "[runner] command %d submitted\n", message->runnerPid);
        sprintf(systemMessages[1], "[runner] executing command %d...\n", message->runnerPid);
        sprintf(systemMessages[2], "[runner] command %d finished\n", message->runnerPid);
    }

    else if(strcmp(argv[1], "-s") == 0){
        message = createMessage(END, getpid(), 0, "", fifoPrivado);
        write(fifo, message, sizeof(Message));

        strcpy(systemMessages[0], "[runner] sent shutdown notification\n");
        strcpy(systemMessages[1], "[runner] waiting for controller to shutdown...\n");
        strcpy(systemMessages[2], "[runner] controller exited.\n");
    }

    else if(strcmp(argv[1], "-c") == 0){
        message = createMessage(STATUS, getpid(), 0, "", fifoPrivado);
        write(fifo, message, sizeof(Message));

        strcpy(systemMessages[0], "");
        strcpy(systemMessages[1], "");
        strcpy(systemMessages[2], "");
    }

    write(1, systemMessages[0], 64);

    if(strcmp(argv[1], "-s") == 0){
        write(1, systemMessages[1], 64);
        int fdPrivado = open(fifoPrivado, O_RDONLY);
        int resposta;
        read(fdPrivado, &resposta, sizeof(int));
    }
    
    if(strcmp(argv[1], "-e") == 0){
        int fdPrivado = open(fifoPrivado, O_RDONLY);
        write(1, systemMessages[1], 64);
        int resposta;
        read(fdPrivado, &resposta, sizeof(int));

        Command *pipeline = parsePipeline(argv[3], &numCommands);

        if(numCommands == 1)
            execute(&pipeline[0]);
        else
            executePipeline(pipeline, numCommands);

        message->type = DONE;
        write(fifo, message, sizeof(Message));
    }

    write(1, systemMessages[2], 64);

    if(strcmp(argv[1], "-c") == 0){
        int fdPrivado = open(fifoPrivado, O_RDONLY);
        write(1, systemMessages[1], 64);
        Stats *stats = malloc(sizeof(Stats));
        read(fdPrivado, stats, sizeof(Stats));

        write(1, "---\nExecuting\n", 15);

        for(int i = 0; i < stats->numExecucao; i++){
            char linha[64];
            snprintf(linha, sizeof(linha), "user-id %d - command-id %d\n", stats->usersExec[i], stats->commandExec[i]);
            write(1, linha, strlen(linha));
        }

        write(1, "---\nScheduled\n", 15);

        for(int i = 0; i < stats->numEspera; i++){
            char linha[64];
            snprintf(linha, sizeof(linha), "user-id %d - command-id %d\n", stats->usersEspera[i], stats->commandEspera[i]);
            write(1, linha, strlen(linha));
        }

        free(stats);
    }

    close(fifo);

    free(message);
    freeSystemMessages(systemMessages);

    return 0;
}