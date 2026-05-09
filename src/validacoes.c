#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

int validaModoUtilizacao(char* modoUtilizacao){
    if(strcmp(modoUtilizacao, "-e") != 0 && strcmp(modoUtilizacao, "-c") != 0 && strcmp(modoUtilizacao, "-s") != 0)
        return 0;

    return 1;
}

void validaArgumentos(int argc, char* argv[]){
    if(argc < 2) {
        write(2, "Estrutura: ./runner -e <user-id> <comando>\n           ./runner -c            \n           ./runner -s\n", 102);
        exit(1);
    }

    if(validaModoUtilizacao(argv[1]) == 0){
        write(2, "Erro: modo de utilização não existe (-e, -c, -s)\n", 53);
        exit(1);
    }

    if(strcmp(argv[1], "-e") == 0 && argc < 4){
        write(2, "Uso: ./runner -e <user-id> <comando>\n", 38);
        exit(1);
    }
}