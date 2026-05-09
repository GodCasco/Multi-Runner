#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include "execute.h"

void applyOpps(Command *command){
    int fd;

    if(strlen(command->opp) == 0) return;

    if(strlen(command->file) == 0){
            write(2, "Erro: file path inválido\n", 27);
            _exit(1);
    }

    if(strcmp(command->opp, ">") == 0){
            fd = open(command->file, O_WRONLY | O_CREAT | O_TRUNC, 0666);
            dup2(fd, 1);
    }

    else if(strcmp(command->opp, "<") == 0){
        fd = open(command->file, O_RDONLY, 0666);
        dup2(fd, 0);
    }

    else if(strcmp(command->opp, "2>") == 0){
        fd = open(command->file, O_WRONLY | O_CREAT | O_TRUNC, 0666);
        dup2(fd, 2);
    }

    if(fd == -1){
        write(2, "Erro: open falhou\n", 18);
        _exit(1);
    }

    close(fd);
}

void execute(Command *command){
    pid_t pid;

    if ((pid = fork()) == 0){
        applyOpps(command);
        execvp(command->args[0], command->args);
        
        write(2, "Erro: execvp falhou\n", 20);
        _exit(1);
    }

    else{
        waitpid(pid, NULL, 0);
    }
}

void executePipeline(Command *pipeline, int n){
    pid_t pids[n];
    int fildes[n-1][2];

    for(int i = 0; i < n; i++){
        if(pipe(fildes[i]) == -1){
            write(2, "Erro: pipe falhou", 18);
            _exit(1);
        }
    }

    for (int i = 0; i < n; i++){
        if((pids[i] = fork()) == -1){
            write(2, "Erro: fork falhou\n", 19);
            _exit(1);
        }

        if (pids[i] == 0){
            if (i > 0)
                dup2(fildes[i-1][0], 0);
            if (i < n - 1)
                dup2(fildes[i][1], 1);

            for(int j = 0; j < n - 1; j++){
                close(fildes[j][0]);
                close(fildes[j][1]);
            }

            applyOpps(&pipeline[i]);
            execvp(pipeline[i].args[0], pipeline[i].args);
            write(2, "Erro: execvp falhou\n", 20);
            _exit(1);
        }
    }

    for(int j = 0; j < n - 1; j++){
        close(fildes[j][0]);
        close(fildes[j][1]);
    }

    for(int i = 0; i < n; i++)
        waitpid(pids[i], NULL, 0);
}