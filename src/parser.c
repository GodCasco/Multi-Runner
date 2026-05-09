#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"

Command* parsePipeline(char* args, int* numCommands){
    char* argsDup = strdup(args);
    char** segments = malloc(sizeof(char*) * 10);
    int cmdCount = 0;

    char* segment = strtok(argsDup, "|");
    while (segment != NULL && cmdCount < 10){
        segments[cmdCount++] = strdup(segment);
        segment = strtok(NULL, "|");
    }

    Command* pipeline = malloc(sizeof(Command) * cmdCount);

    for (int i = 0; i < cmdCount; i++){
        pipeline[i].args = malloc(sizeof(char*) * 64);
        pipeline[i].opp[0] = '\0';
        pipeline[i].file[0] = '\0';

        int argCount = 0;

        char* token = strtok(segments[i], " \t\n");
        while (token != NULL){
            if(strcmp(token, "<") == 0 || strcmp(token, ">") == 0 || strcmp(token, "2>") == 0){
                strcpy(pipeline[i].opp, token);
                token = strtok(NULL, " \t\n");
                if(token != NULL) strcpy(pipeline[i].file, token);
            }
            
            else 
                pipeline[i].args[argCount++] = strdup(token);

            token = strtok(NULL, " \t\n");
        }
        pipeline[i].args[argCount] = NULL;
        pipeline[i].numArgs = argCount;
        
        free(segments[i]);
    }

    *numCommands = cmdCount;
    free(segments);
    free(argsDup);

    return pipeline;
}